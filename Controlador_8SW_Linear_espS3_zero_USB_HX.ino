#include <SPI.h>
#include <EEPROM.h>
#include <Adafruit_NeoPixel.h>
#include <Arduino.h>
#include <MIDI.h>
#include "WiFiManager.h"  // https://github.com/tzapu/WiFiManager
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiUdp.h>

/*#include <math.h>
#include "USB.h"
#include "USBMIDI.h"*/

/*#include <NimBLEDevice.h>
#include <NimBLEAdvertisedDevice.h>
#include "NimBLEEddystoneURL.h"
#include "NimBLEEddystoneTLM.h"
#include "NimBLEBeacon.h"*/

#define ENDIAN_CHANGE_U16(x) ((((x)&0xFF00) >> 8) + (((x)&0xFF) << 8))

//int scanTime = 5;  //In seconds
//BLEScan* pBLEScan;

#include <Adafruit_GFX.h>     // Core graphics library
#include <Adafruit_ST7789.h>  // Hardware-specific library for ST7789
#include <HardwareSerial.h>

#include <Fonts/FreeMonoBoldOblique12pt7b.h>
#include <Fonts/FreeSerif9pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeMonoBoldOblique24pt7b.h>
#include <Fonts/FreeMonoBoldOblique18pt7b.h>

void startUpdateMode();
void startNormalMode();
void enableUpdateMode();

// esp32 S3 ZERO
#define TFT_RST 7  // Or set to -1 and connect to Arduino RESET pin
#define TFT_DC 8
#define TFT_CS 9
#define TFT_MOSI 16  // Data out
#define TFT_SCLK 15  // Clock out

#define DELAYVAL 80

// Definições dos LEDs Neopixel
#define NEOPIXEL_PIN 14  // Pino para LEDs Neopixel
#define NUMPIXELS 8      // Número de LEDs Neopixel

#define SCREEN_WIDTH 160
#define SCREEN_HEIGHT 128
#define FRAME_WIDTH 100
#define FRAME_HEIGHT 100

// Instâncias SPI
SPIClass SPI_DISPLAY(SPI);  // SPI para o Display (utilizando SPI padrão)
// Inicializa o Neopixel
Adafruit_NeoPixel pixels(NUMPIXELS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);
// Instanciação do display
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
//Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);
WiFiManager wm;
//USBMIDI MIDI;
#define ENDIAN_CHANGE_U16(x) ((((x)&0xFF00) >> 8) + (((x)&0xFF) << 8))

int timeout = 200;

#include "botoes.h"
#include "constantes.h"



#define MIDI_SERIAL_NUM 1  // Número da porta serial (0 ou 1)
#define MIDI_SERIAL_TX 39  // Pino TX da UART
#define MIDI_SERIAL_RX 40  // Pino RX da UART

HardwareSerial MIDI_SERIAL(MIDI_SERIAL_NUM);
#define EEPROM_SIZE 1011

void on_off_Ble();
void Select_AP();

void setup() {
  EEPROM.begin(EEPROM_SIZE);
  midi_channel = EEPROM.read(midiCh);
  MIDI_SERIAL.begin(31250, SERIAL_8N1, MIDI_SERIAL_RX, MIDI_SERIAL_TX);  // Configuração da comunicação MIDI
  Serial.begin(115200);
  WiFiManager wm;
  //MIDI.begin();
  // USB.begin();

  init_buttons();

  // Inicializa o display ST7789
  SPI_DISPLAY.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.setSPISpeed(24000000);    // Ajusta a velocidade SPI do display
  tft.init(170, 320);           // Inicializa o display com o tamanho adequado
  tft.setRotation(3);           // Define a rotação do display
  tft.fillScreen(ST77XX_BLUE);  // Preenche o fundo com Azul


  pixels.begin();
  pixels.clear();
  pixels.setBrightness(70);
  pixels.show();

  if (digitalRead(Btn6) == LOW) {
    // Após o update, altera a flag para Modo Update
    updateEeprom(UPDATE_FLAG_ADDR, 0);
    ESP.restart();
  }
  if (digitalRead(Btn5) == LOW) {
    // Após o update, altera a flag para iniciar normalmente
    updateEeprom(UPDATE_FLAG_ADDR, 1);
    ESP.restart();
  }


  // Lê o valor da variável "update" na EEPROM
  updateFlag = EEPROM.read(UPDATE_FLAG_ADDR);

  if (updateFlag == 0) {
    Serial.println("Entrando no modo Update...");
    tft.fillScreen(ST77XX_BLUE);
    tft.setFont();
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(10, 15);
    tft.setTextSize(2);
    tft.print("Wifi_Manager");
    tft.setCursor(10, 50);
    tft.print("IP 192.168.4.1");
    tft.setCursor(10, 100);
    tft.print("Senha:");
    tft.setCursor(10, 130);
    tft.print("password");
    Select_AP();

  } else {
    Serial.println("Iniciando normalmente...");
    startNormalMode();

    if (digitalRead(Btn8) == LOW) {
      clear_memo();
    }

    // Ble_On_Off = 0;
    compilacao_num();

    blinkRed();
    tft.fillScreen(ST77XX_BLUE);
    Modo = EEPROM.read(storeModo);
    modo_init();
  }
}
void loop() {
  load_buttons();
  if (Modo == MODO_BANCO) {
    up_down_bank();
    if (counter1 == 0) {
      bancoA_AM();
      efx_in();
      //on_off_Ble();
      checkForModeChange();
      editAmpero();
      menu_global_init();
    } else if (counter1 == 1) {
      bancoB_AM();
      efx_in();
      //on_off_Ble();
      checkForModeChange();
      editAmpero();
      menu_global_init();
    } else if (counter1 == 2) {
      bancoC_AM();
      efx_in();
      //on_off_Ble();
      checkForModeChange();
      editAmpero();
      menu_global_init();
    }
  } else if (Modo == MODO_PRESET) {
    modo_cenas_efx();
    checkForModeChange();
  } else if (Modo == MODO_TANK_G) {
    on_off_Ble();
    tank_G();
    checkForModeChange();
  } else if (Modo == MODO_EFX) {
    btEFX__3_5();
    print_pedals_3_5();
    exit_efx();
  } else if (Modo == MODO_MENU) {
    scroll_edit_menu();
    if (menu == 0) {
      editProgram_Ampero();
    }
    if (menu == 1) {
      save_efx();
    }
    if (menu == 2) {
      update();
    }
    if (menu == 3) {
      reset_global();
    }
    if (menu == 4) {
      exit();
    }
  }
}


//class MyAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks {
/*** Only a reference to the advertised device is passed now
      void onResult(BLEAdvertisedDevice advertisedDevice) { **/
/* void onResult(BLEAdvertisedDevice *advertisedDevice) {
    if (advertisedDevice->haveName()) {
      Serial.print("Device name: ");
      Serial.println(advertisedDevice->getName().c_str());
      Serial.println("");
    }
    print_scan_name_BLE(advertisedDevice->getName().c_str());
    saveStringToEEPROM(advertisedDevice->getName().c_str());


    if (advertisedDevice->haveServiceUUID()) {
      BLEUUID devUUID = advertisedDevice->getServiceUUID();
      Serial.print("Found ServiceUUID: ");
      Serial.println(devUUID.toString().c_str());
      Serial.println("");
    } else {
      if (advertisedDevice->haveManufacturerData() == true) {
        std::string strManufacturerData = advertisedDevice->getManufacturerData();

        uint8_t cManufacturerData[100];
        strManufacturerData.copy((char *)cManufacturerData, strManufacturerData.length(), 0);

        if (strManufacturerData.length() == 25 && cManufacturerData[0] == 0x4C && cManufacturerData[1] == 0x00) {
          Serial.println("Found an iBeacon!");
          BLEBeacon oBeacon = BLEBeacon();
          oBeacon.setData(strManufacturerData);
          Serial.printf("iBeacon Frame\n");
          Serial.printf("ID: %04X Major: %d Minor: %d UUID: %s Power: %d\n", oBeacon.getManufacturerId(), ENDIAN_CHANGE_U16(oBeacon.getMajor()), ENDIAN_CHANGE_U16(oBeacon.getMinor()), oBeacon.getProximityUUID().toString().c_str(), oBeacon.getSignalPower());
        } else {
          Serial.println("Found another manufacturers beacon!");
          Serial.printf("strManufacturerData: %d ", strManufacturerData.length());
          for (int i = 0; i < strManufacturerData.length(); i++) {
            Serial.printf("[%X]", cManufacturerData[i]);
          }
          Serial.printf("\n");
        }
      }
      return;
    }

    BLEUUID eddyUUID = (uint16_t)0xfeaa;

    if (advertisedDevice->getServiceUUID().equals(eddyUUID)) {
      std::string serviceData = advertisedDevice->getServiceData(eddyUUID);
      if (serviceData[0] == 0x10) {
        Serial.println("Found an EddystoneURL beacon!");
        BLEEddystoneURL foundEddyURL = BLEEddystoneURL();

        foundEddyURL.setData(serviceData);
        std::string bareURL = foundEddyURL.getURL();
        if (bareURL[0] == 0x00) {
          Serial.println("DATA-->");
          for (int idx = 0; idx < serviceData.length(); idx++) {
            Serial.printf("0x%08X ", serviceData[idx]);
          }
          Serial.println("\nInvalid Data");
          return;
        }

        Serial.printf("Found URL: %s\n", foundEddyURL.getURL().c_str());
        Serial.printf("Decoded URL: %s\n", foundEddyURL.getDecodedURL().c_str());
        Serial.printf("TX power %d\n", foundEddyURL.getPower());
        Serial.println("\n");
      } else if (serviceData[0] == 0x20) {
        Serial.println("Found an EddystoneTLM beacon!");
        BLEEddystoneTLM foundEddyURL = BLEEddystoneTLM();
        foundEddyURL.setData(serviceData);

        Serial.printf("Reported battery voltage: %dmV\n", foundEddyURL.getVolt());
        Serial.printf("Reported temperature from TLM class: %.2fC\n", (double)foundEddyURL.getTemp());
        int temp = (int)serviceData[5] + (int)(serviceData[4] << 8);
        float calcTemp = temp / 256.0f;
        Serial.printf("Reported temperature from data: %.2fC\n", calcTemp);
        Serial.printf("Reported advertise count: %d\n", foundEddyURL.getCount());
        Serial.printf("Reported time since last reboot: %ds\n", foundEddyURL.getTime());
        Serial.println("\n");
        Serial.print(foundEddyURL.toString().c_str());
        Serial.println("\n");
      }
    }
  }
};*/

void Select_AP() {
  boolean AP_Edit = true;

  while (AP_Edit) {
    WiFiManager wm;
    wm.setBreakAfterConfig(true);


    // set configportal timeout
    wm.setConfigPortalTimeout(timeout);
    //     wm.setConfigPortalBlocking(false);




    if (!wm.startConfigPortal("W&R-MIDI-UPDATE", "password")) {

      delay(3000);
      //reset and try again, or maybe put it to deep sleep

      //      WirelessType = 0;
      //      AP_Configured = false;
      AP_Edit = false;
      //      ESP.restart();

    }

    else {
      wm.disconnect();

      AP_Edit = false;
      //      ESP.restart();
    }
  }
}