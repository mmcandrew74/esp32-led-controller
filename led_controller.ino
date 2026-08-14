#include <WiFi.h>
#include <ArduinoOTA.h>
#include "secrets.h"

#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

// =====================================================
// HUB75 PANEL CONFIGURATION
// =====================================================

// Start with ONE panel.
// Once this works we'll add the second panel.
#define PANEL_RES_X 64
#define PANEL_RES_Y 32
#define PANEL_CHAIN 1

// ESP32 GPIO assignments.
// These MUST correspond to our physical wiring.

#define R1_PIN   25
#define G1_PIN   26
#define B1_PIN   27

#define R2_PIN   14
#define G2_PIN   12
#define B2_PIN   13

#define A_PIN    23
#define B_PIN    19
#define C_PIN     5
#define D_PIN    17

// Not required for our 32-pixel-high panel.
#define E_PIN    -1

#define LAT_PIN   4
#define OE_PIN   15
#define CLK_PIN  16


MatrixPanel_I2S_DMA *display = nullptr;


// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("Starting Hot Tub LED Display...");


  // ===================================================
  // HUB75 DISPLAY
  // ===================================================

  HUB75_I2S_CFG::i2s_pins pins = {
    R1_PIN,
    G1_PIN,
    B1_PIN,

    R2_PIN,
    G2_PIN,
    B2_PIN,

    A_PIN,
    B_PIN,
    C_PIN,
    D_PIN,
    E_PIN,

    LAT_PIN,
    OE_PIN,
    CLK_PIN
  };

  HUB75_I2S_CFG mxconfig(
    PANEL_RES_X,
    PANEL_RES_Y,
    PANEL_CHAIN,
    pins
  );

  // Conservative speed for initial testing.
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_10M;

  display = new MatrixPanel_I2S_DMA(mxconfig);

  if (!display->begin()) {
    Serial.println("ERROR: Matrix allocation failed!");
  }
  else {
    Serial.println("Matrix initialised.");
  }

  // Deliberately low brightness for first test.
  display->setBrightness8(40);

  display->clearScreen();


  // ===================================================
  // WIFI
  // ===================================================

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());


  // ===================================================
  // OTA
  // ===================================================

  ArduinoOTA
    .onStart([]() {
      Serial.println("OTA Start");
    })

    .onEnd([]() {
      Serial.println("\nOTA End");
    })

    .onProgress([](unsigned int progress, unsigned int total) {
      Serial.printf(
        "Progress: %u%%\r",
        (progress / (total / 100))
      );
    })

    .onError([](ota_error_t error) {

      Serial.printf("Error[%u]: ", error);

      if (error == OTA_AUTH_ERROR)
        Serial.println("Auth Failed");

      else if (error == OTA_BEGIN_ERROR)
        Serial.println("Begin Failed");

      else if (error == OTA_CONNECT_ERROR)
        Serial.println("Connect Failed");

      else if (error == OTA_RECEIVE_ERROR)
        Serial.println("Receive Failed");

      else if (error == OTA_END_ERROR)
        Serial.println("End Failed");
    });

  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.begin();

  Serial.println("OTA Ready");


  // ===================================================
  // FIRST LED TEST
  // ===================================================

  display->clearScreen();

  // RED
  display->fillRect(
    2,
    2,
    18,
    28,
    display->color565(255, 0, 0)
  );

  // GREEN
  display->fillRect(
    23,
    2,
    18,
    28,
    display->color565(0, 255, 0)
  );

  // BLUE
  display->fillRect(
    44,
    2,
    18,
    28,
    display->color565(0, 0, 255)
  );

  Serial.println("RGB test pattern drawn.");
}


// =====================================================
// LOOP
// =====================================================

void loop() {

  ArduinoOTA.handle();

  static unsigned long last = 0;

  if (millis() - last > 2000) {
    Serial.println("OTA is AWESOME!");
    last = millis();
  }
}