#include "UART.h"
#include "Commands.h"
#include <RadioLib.h>
#include <Adafruit_NeoPixel.h>
#include <TinyGPS++.h>
#include <string.h>
#include <EEPROM.h>

// LoRa SPI

#define SCK 5
#define MISO 6
#define MOSI 7

SPIClass spiLoRa(FSPI);

// LoRa

#define L_CS 8
#define L_DIO0 9
#define L_RST 4

SX1278 radio = new Module(L_CS, L_DIO0, L_RST, -1, spiLoRa);

// Led Debug

#define LED_COUNT 1
#define LED_PIN 1
Adafruit_NeoPixel WS2812B(LED_COUNT, LED_PIN, NEO_GRBW + NEO_KHZ800);

// GNSS

static const int GNSS_RESET_PIN = 10;
static const int GNSS_TX = 18; // TX z L86
static const int GNSS_RX = 17; // RX z L86
TinyGPSPlus gps;

// Parser objets

Commands comm;
UARTReader UR;
UARTSender US;
byte *decodeByte;
size_t len;

// Debug Variables

float PSRAM_SIZE;
float FLASH_SIZE;