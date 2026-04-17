/*
 * LuxNode - Smart Light Sensor
 * ESP8266 + BH1750 + Sinric Pro
 * ─────────────────────────────────────────────────────────────────────────────
 * Alexa integration via Sinric Pro (proper illuminance sensor type)
 *   - Appears in Alexa as a Smart Home sensor
 *   - Brightness available as a Routine trigger
 *   - Works with voice: "Alexa, what's the brightness of Light Sensor?"
 *
 * Also provides:
 *   - Web dashboard   http://lightsensor.local
 *   - REST API        /api/current   /api/history   /api/history/clear
 *
 * Required libraries (all via Arduino Library Manager):
 *   BH1750                    Christopher Laws
 *   SinricPro                 Boris Jaeger
 *   WebSockets                Markus Sattler   (SinricPro dependency)
 *   ArduinoJson               Benoit Blanchon  (SinricPro dependency, v6 or v7)
 *   ESPAsyncWebServer         me-no-dev  <- GitHub ZIP: me-no-dev/ESPAsyncWebServer
 *   ESPAsyncTCP               me-no-dev  <- GitHub ZIP: me-no-dev/ESPAsyncTCP
 *
 * Board : NodeMCU 1.0 (ESP-12E)  or  Wemos D1 Mini
 * I2C   : SDA = D2 (GPIO4)   SCL = D1 (GPIO5)
 *
 * SETUP STEPS (do these before flashing):
 *   1. Create a free account at https://sinric.pro
 *   2. Add a new device -> type "Temperature Sensor" (also reports illuminance)
 *      Better: type "Motion Sensor" has illuminance -- or use Custom Device.
 *      BEST:   Dashboard -> Devices -> Add -> type "Temperature & Humidity Sensor"
 *              then enable the Illuminance capability in the device settings.
 *   3. Copy your APP_KEY, APP_SECRET and DEVICE_ID from the Sinric Pro dashboard
 *   4. Paste them into the CONFIG section below
 *   5. In the Alexa app, enable the "Sinric Pro" skill and link your account
 */

#include <Arduino.h>
#include <Wire.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <BH1750.h>
#include <SinricPro.h>
#include <SinricProContactsensor.h>   // exposes illuminance capability
#include <ESPAsyncWebServer.h>
#include "web_page_alexa.h"

// ─── CONFIG ──────────────────────────────────────────────────────────────────
const char* WIFI_SSID    = "WaWi";
const char* WIFI_PASS    = "Popcorn-2000";
const char* DEVICE_NAME  = "Light Sensor";   // mDNS hostname (Alexa name set in Sinric dashboard)

// Sinric Pro credentials -- copy from https://sinric.pro/dashboard
#define APP_KEY           "fd8952bf-d301-4ff6-8291-d74b7f5873bb"
#define APP_SECRET        "ce6066d2-2dfb-46bd-a27d-96aed183cb36-6a5805b5-a83e-497d-94d7-fcab31ad660b"
#define CONTACT_ID        "69c8e073c2dbd7108b48bbaa"  

#define BAUD_RATE         115200                // Change baudrate to your need
#define CONTACT_PIN       5                   // PIN where contactsensor is connected to
                                              // LOW  = contact is open
                                              // HIGH = contact is closed
bool lastContactState = false;
unsigned long lastChange = 0;
/**
 * @brief Checks contactsensor connected to CONTACT_PIN
 *
 * If contactsensor state has changed, send event to SinricPro Server
 * state from digitalRead():
 *      HIGH = contactsensor is closed
 *      LOW  = contactsensor is open
 */
void handleContactsensor() {
  if (SinricPro.isConnected() == false) {
    Serial.printf("[SINRIC] Not connected to Sinric Pro...!\r\n");
    return; 
  }

  unsigned long actualMillis = millis();                // millis is a function that returns runtime in ms (max ~50 days)
  if (actualMillis - lastChange < 250) return;          // debounce contact state transitions (same as debouncing a pushbutton)

  bool actualContactState = false;  // digitalRead(CONTACT_PIN);   // read actual state of contactsensor

  if (actualContactState != lastContactState) {         // if state has changed
    Serial.printf("[SINRIC] Contactsensor is %s now\r\n", actualContactState?"closed":"open");   // %s is a string placeholder, the ? is a c++ 'if ..else' construct
    lastContactState = actualContactState;              // update last known state
    lastChange = actualMillis;                          // update debounce time
    SinricProContactsensor &myContact = SinricPro[CONTACT_ID]; // get contact sensor device  (data type SinricProContactsensor refereced to myContact)
    myContact.sendContactEvent(actualContactState);      // send event with actual state
  }
}


const uint32_t SAMPLE_MS      = 10000;   // send to Sinric every 10 s
const uint32_t SINRIC_MIN_MS  = 60000;   // Sinric rate-limit: don't push faster than 1/min
const uint16_t HIST_SIZE      = 144;     // 12 h of 5-min averages
// ─────────────────────────────────────────────────────────────────────────────

BH1750         lightMeter(0x23);
AsyncWebServer server(80);

// History ring buffer
struct Entry { uint32_t ts; float lux; };
Entry    history[HIST_SIZE];
uint16_t histHead  = 0;
uint16_t histCount = 0;

// 5-min accumulator
float    accumLux   = 0;
uint8_t  accumCount = 0;
uint32_t lastAvgMs  = 0;

float    currentLux    = 0;
uint32_t lastSampleMs  = 0;
uint32_t lastSinricMs  = 0;
uint32_t bootTime      = 0;

static char jsonBuf[4096];

// ── Helpers ───────────────────────────────────────────────────────────────────
const char* luxCategory(float lux) {
    if (lux < 1)     return "Dark";
    if (lux < 50)    return "Dim";
    if (lux < 300)   return "Indoor";
    if (lux < 1000)  return "Bright";
    if (lux < 10000) return "Very Bright";
    return "Direct Sunlight";
}

void pushHistory(float lux) {
    history[histHead] = { (millis() - bootTime) / 1000, lux };
    histHead = (histHead + 1) % HIST_SIZE;
    if (histCount < HIST_SIZE) histCount++;
}

const char* statusJson() {
    snprintf(jsonBuf, sizeof(jsonBuf),
        "{\"device\":\"%s\",\"lux\":%.1f,\"category\":\"%s\","
        "\"uptime\":%lu,\"ip\":\"%s\",\"rssi\":%d,\"samples\":%u}",
        DEVICE_NAME, currentLux, luxCategory(currentLux),
        (unsigned long)((millis() - bootTime) / 1000),
        WiFi.localIP().toString().c_str(),
        (int)WiFi.RSSI(), (unsigned int)histCount);
    return jsonBuf;
}

const char* historyJson() {
    int pos = 0;
    pos += snprintf(jsonBuf + pos, sizeof(jsonBuf) - pos, "{\"history\":[");
    uint16_t start = (histCount < HIST_SIZE) ? 0 : histHead;
    for (uint16_t i = 0; i < histCount; i++) {
        uint16_t idx = (start + i) % HIST_SIZE;
        pos += snprintf(jsonBuf + pos, sizeof(jsonBuf) - pos,
                        "%s{\"ts\":%lu,\"lux\":%.1f}",
                        i ? "," : "",
                        (unsigned long)history[idx].ts,
                        history[idx].lux);
        if (pos >= (int)sizeof(jsonBuf) - 32) break;
    }
    snprintf(jsonBuf + pos, sizeof(jsonBuf) - pos, "]}");
    return jsonBuf;
}

// ── Sinric Pro ────────────────────────────────────────────────────────────────
// SinricProMotionsensor includes illuminance (lux) reporting.
// We ignore the motion-detection aspect and only use sendIlluminanceEvent().
// void setupSinric() {
//     SinricProMotionsensor& motionSensor =
//         SinricPro[DEVICE_ID];
// 
//     // Optional: handle any inbound power state commands from Alexa
//     motionSensor.onPowerState([](const String& id, bool& state) -> bool {
//         return true; // accept but ignore
//     });
// 
//     SinricPro.onConnected([]()    { Serial.println(F("[Sinric] Connected")); });
//     SinricPro.onDisconnected([]() { Serial.println(F("[Sinric] Disconnected")); });
// 
//     SinricPro.begin(APP_KEY, APP_SECRET);
// }
// setup function for SinricPro
void setupSinricPro() {
  // add device to SinricPro
  SinricProContactsensor& myContact = SinricPro[CONTACT_ID];

  // setup SinricPro
  SinricPro.onConnected([](){ Serial.printf("[SINRIC] Connected to SinricPro\r\n"); });
  SinricPro.onDisconnected([](){ Serial.printf("[SINRIC] Disconnected from SinricPro\r\n"); });
  SinricPro.begin(APP_KEY, APP_SECRET);
}


// void sendLuxToSinric(float lux) {
//     SinricProMotionsensor& motionSensor = SinricPro[DEVICE_ID];
//     bool success = motionSensor.sendIlluminanceEvent(lux);
//     if (success) {
//         Serial.printf("[Sinric] Sent %.1f lx\n", lux);
//     } else {
//         Serial.println(F("[Sinric] Send failed (rate limited or offline)"));
//     }
// }

// ── Web server ────────────────────────────────────────────────────────────────
void setupWebServer() {
    server.on("/", HTTP_GET, [](AsyncWebServerRequest* r) {
        r->send_P(200, "text/html", DASHBOARD_HTML);
    });
    server.on("/api/current", HTTP_GET, [](AsyncWebServerRequest* r) {
        r->send(200, "application/json", statusJson());
    });
    server.on("/api/history", HTTP_GET, [](AsyncWebServerRequest* r) {
        r->send(200, "application/json", historyJson());
    });
    server.on("/api/history/clear", HTTP_DELETE, [](AsyncWebServerRequest* r) {
        histHead = histCount = 0;
        r->send(200, "application/json", "{\"ok\":true}");
    });
    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
    server.onNotFound([](AsyncWebServerRequest* r) {
        r->send(404, "text/plain", "Not found");
    });
    server.begin();
    Serial.println(F("[HTTP] Server started"));
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void setup() {
    delay (200);
    Serial.begin(BAUD_RATE);
    delay(200);
    Serial.println(F("\n=== LuxNode Sinric v1.Mod 02 ==="));

    Wire.begin(D2, D1);   // D2=SDA, D1=SCL
    Wire.setClock(400000);
    if (!lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
        Serial.println(F("[BH1750] Not found -- check wiring!"));
        while (true) delay(500);
    }
    Serial.println(F("[BH1750] OK"));

    WiFi.mode(WIFI_STA);
    WiFi.hostname(DEVICE_NAME);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print(F("[WiFi] Connecting"));
    while (WiFi.status() != WL_CONNECTED) {
        delay(500); Serial.print('.'); yield();
    }
    Serial.printf("\n[WiFi] IP: %s\n", WiFi.localIP().toString().c_str());

    bootTime = millis();

    if (MDNS.begin(DEVICE_NAME)) {
        MDNS.addService("http", "tcp", 80);
        Serial.printf("[mDNS] http://%s.local\n", DEVICE_NAME);
    }

    // setupSinric();
    setupWebServer();
    setupSinricPro();

    Serial.println(F("[BOOT] Ready\n"));
}

// ── Loop ──────────────────────────────────────────────────────────────────────
void loop() {
    handleContactsensor();
    SinricPro.handle();
    MDNS.update();
    yield();

    uint32_t now = millis();

    if (now - lastSampleMs >= SAMPLE_MS) {
        lastSampleMs = now;
        float lux = lightMeter.readLightLevel();
        if (lux >= 0) {
            currentLux = lux;

            // // Push to Sinric Pro (rate-limited to once per minute max)
            // if (now - lastSinricMs >= SINRIC_MIN_MS || lastSinricMs == 0) {
            //     sendLuxToSinric(lux);
            //     lastSinricMs = now;
            // }

            // Accumulate for 5-min history average
            accumLux += lux;
            accumCount++;
            if (now - lastAvgMs >= 300000UL || lastAvgMs == 0) {
                pushHistory(accumCount ? accumLux / accumCount : lux);
                accumLux = 0; accumCount = 0; lastAvgMs = now;
            }

            Serial.printf("[LUX] %.1f lx  %-16s  heap=%u\n",
                          lux, luxCategory(lux), ESP.getFreeHeap());
        }
    }
}
