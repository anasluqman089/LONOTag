#include <Arduino.h>
#include <SPI.h>
#include <bluefruit.h>
#include <Adafruit_SPIFlash.h>

#define BTN_PIN   D0
#define RST_PIN   D1
#define BUSY_PIN  D2
#define DC_PIN    D3
#define PWR_PIN   D4
#define CS_PIN    D7
#define SCK_PIN   D8
#define MOSI_PIN  D10

#define IMG_SIZE  28800
#define MAX_SLOTS 8

#define SERVICE_UUID   "19b10000-e8f2-537e-4f6c-d104768a1214"
#define CMD_CHAR_UUID  "19b10001-e8f2-537e-4f6c-d104768a1214"
#define DATA_CHAR_UUID "19b10002-e8f2-537e-4f6c-d104768a1214"

Adafruit_FlashTransport_QSPI flashTransport;
Adafruit_SPIFlash flash(&flashTransport);

BLEService lonotagService(SERVICE_UUID);
BLECharacteristic cmdChar(CMD_CHAR_UUID);
BLECharacteristic dataChar(DATA_CHAR_UUID);

uint8_t imgBuffer[IMG_SIZE];
volatile uint32_t rxOffset = 0;
volatile uint8_t targetSlot = 0;
volatile bool refreshPending = false;
uint8_t currentSlot = 0;
bool bleActive = false;
unsigned long bleStartTime = 0;

void epdSendCommand(uint8_t cmd) {
  digitalWrite(DC_PIN, LOW);
  digitalWrite(CS_PIN, LOW);
  SPI.transfer(cmd);
  digitalWrite(CS_PIN, HIGH);
}

void epdSendData(uint8_t data) {
  digitalWrite(DC_PIN, HIGH);
  digitalWrite(CS_PIN, LOW);
  SPI.transfer(data);
  digitalWrite(CS_PIN, HIGH);
}

void epdWaitBusy() {
  delay(10);
  while (digitalRead(BUSY_PIN) == LOW) {
    delay(10);
  }
}

void epdPowerOn() {
  digitalWrite(PWR_PIN, HIGH);
  delay(20);
  SPI.begin();
  SPI.beginTransaction(SPISettings(4000000, MSBFIRST, SPI_MODE0));

  digitalWrite(RST_PIN, HIGH);
  delay(20);
  digitalWrite(RST_PIN, LOW);
  delay(2);
  digitalWrite(RST_PIN, HIGH);
  delay(20);
  epdWaitBusy();

  epdSendCommand(0x4D);
  epdSendData(0x78);

  epdSendCommand(0x00);
  epdSendData(0x0F);
  epdSendData(0x29);

  epdSendCommand(0x06);
  epdSendData(0x0D);
  epdSendData(0x12);
  epdSendData(0x30);
  epdSendData(0x20);
  epdSendData(0x19);
  epdSendData(0x2A);
  epdSendData(0x22);

  epdSendCommand(0x50);
  epdSendData(0x37);

  epdSendCommand(0x61);
  epdSendData(0x00);
  epdSendData(0xF0);
  epdSendData(0x00);
  epdSendData(0xF0);

  epdSendCommand(0xE3);
  epdSendData(0x22);

  epdSendCommand(0x04);
  epdWaitBusy();
}

void epdPowerOff() {
  epdSendCommand(0x02);
  epdSendData(0x00);
  epdWaitBusy();

  epdSendCommand(0x07);
  epdSendData(0xA5);
  delay(10);

  SPI.endTransaction();
  SPI.end();
  digitalWrite(CS_PIN, LOW);
  digitalWrite(DC_PIN, LOW);
  digitalWrite(RST_PIN, LOW);
  digitalWrite(PWR_PIN, LOW);
}

void epdDisplayBuffer(const uint8_t* buf) {
  epdPowerOn();

  epdSendCommand(0x10);
  digitalWrite(DC_PIN, HIGH);
  digitalWrite(CS_PIN, LOW);
  for (uint32_t i = 0; i < IMG_SIZE; i++) {
    SPI.transfer(buf[i]);
  }
  digitalWrite(CS_PIN, HIGH);

  epdSendCommand(0x12);
  epdSendData(0x00);
  epdWaitBusy();

  epdPowerOff();
}
