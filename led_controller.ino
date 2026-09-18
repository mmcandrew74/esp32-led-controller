#include <WiFi.h>
#include <ArduinoOTA.h>
#include "secrets.h"

#include "ESP32-HUB75-MatrixPanel-I2S-DMA.h"
#include "ESP32-VirtualMatrixPanel-I2S-DMA.h"

// ======================================================
// PANEL CONFIGURATION
// ======================================================

// Each physical panel is 64 x 32
#define PANEL_RES_X 64
#define PANEL_RES_Y 32

// Two panels side-by-side
#define NUM_ROWS 1
#define NUM_COLS 2

// One horizontal chain
#define VIRTUAL_MATRIX_CHAIN_TYPE CHAIN_NONE


// ======================================================
// ESP32 -> HUB75 PIN MAPPING
// ======================================================

HUB75_I2S_CFG::i2s_pins _pins = {
  25,   // R1
  26,   // G1
  27,   // B1

  14,   // R2
  12,   // G2
  13,   // B2

  23,   // A
  19,   // B
   5,   // C
  17,   // D
  -1,   // E - not used

   4,   // LAT
  15,   // OE
  16    // CLK
};


// ======================================================
// DISPLAY OBJECTS
// ======================================================

MatrixPanel_I2S_DMA *dma_display = nullptr;
VirtualMatrixPanel *display = nullptr;


// ======================================================
// SETUP
// ======================================================

void setup()
{
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("Starting Hot Tub LED Display...");


  // ----------------------------------------------------
  // Configure HUB75 DMA
  //
  // 1/8 scan panels are represented to the DMA engine
  // as double-width / half-height.
  // ----------------------------------------------------

  HUB75_I2S_CFG mxconfig(
    PANEL_RES_X * 2,
    PANEL_RES_Y / 2,
    NUM_ROWS * NUM_COLS,
    _pins
  );

  mxconfig.clkphase = false;


  // ----------------------------------------------------
  // Create physical DMA display
  // ----------------------------------------------------

  dma_display = new MatrixPanel_I2S_DMA(mxconfig);

  // Keep brightness fairly low while testing
  dma_display->setBrightness8(40);

  if (!dma_display->begin())
  {
    Serial.println("ERROR: DMA memory allocation failed!");
    return;
  }

  dma_display->clearScreen();

  Serial.println("DMA display initialised.");


  // ----------------------------------------------------
  // Create virtual 128 x 32 display
  // ----------------------------------------------------

  display = new VirtualMatrixPanel(
    *dma_display,
    NUM_ROWS,
    NUM_COLS,
    PANEL_RES_X,
    PANEL_RES_Y,
    VIRTUAL_MATRIX_CHAIN_TYPE
  );


  // *** IMPORTANT ***
  // Tell the library these are 64x32 1/8 scan panels.
  //
  // The library will now perform the pixel remapping
  // internally.
  // ----------------------------------------------------

  display->setPhysicalPanelScanRate(FOUR_SCAN_32PX_HIGH);


  Serial.print("Virtual display size: ");
  Serial.print(display->width());
  Serial.print(" x ");
  Serial.println(display->height());


  // ====================================================
  // WiFi
  // ====================================================

  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");

  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());


  // ====================================================
  // OTA
  // ====================================================

  ArduinoOTA
    .onStart([]()
    {
      Serial.println("OTA Start");
    })

    .onEnd([]()
    {
      Serial.println("\nOTA End");
    })

    .onProgress([](unsigned int progress, unsigned int total)
    {
      Serial.printf(
        "Progress: %u%%\r",
        progress / (total / 100)
      );
    })

    .onError([](ota_error_t error)
    {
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


  // ====================================================
  // DISPLAY TEST
  // ====================================================

  display->clearScreen();

  display->setTextWrap(false);
  display->setTextSize(2);

  // HOT TUB
  display->setTextColor(
    display->color565(255, 255, 255)
  );

  display->setCursor(2, 2);
  display->print("HOT TUB");


  // 38.5 C
  display->setTextColor(
    display->color565(255, 0, 0)
  );

  display->setCursor(25, 18);
  display->print("38.5C");


  Serial.println("HOT TUB display test drawn.");
}


// ======================================================
// LOOP
// ======================================================

void loop()
{
  ArduinoOTA.handle();

  static unsigned long last = 0;

  if (millis() - last > 5000)
  {
    Serial.println("Hot Tub LED controller running.");
    last = millis();
  }
}