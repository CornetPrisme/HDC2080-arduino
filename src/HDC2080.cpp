#include "HDC2080.h"

#define TEMP_LOW 0x00
#define TEMP_HIGH 0x01
#define HUMIDITY_LOW 0x02
#define HUMIDITY_HIGH 0x03
#define TEMP_MAX 0x05
#define HUMIDITY_MAX 0x06
#define TEMP_THR_L 0x0A
#define TEMP_THR_H 0x0B
#define RH_THR_L 0x0C
#define RH_THR_H 0x0D
#define MEASUREMENT_RATE_CONFIG 0x0E
#define MEASUREMENT_CONFIGURATION 0x0F

HDC2080::HDC2080(uint8_t addr) {
  _addr = addr;
}

void HDC2080::begin(int SDA_PIN, int SDL_PIN) {
  Wire.begin(SDA_PIN, SDL_PIN);
  Wire.setClock(100000);
}

bool HDC2080::readReg(uint8_t regAddr, uint8_t *data) {
    Wire.beginTransmission(_addr);
    Wire.write(regAddr);
    if (Wire.endTransmission(false) != 0){
      return false;
    }
    if (Wire.requestFrom(_addr, 1)) {
      *data = Wire.read();
      return true;
    }
    return false;
}

bool HDC2080::writeReg(uint8_t regAddr, uint8_t data) {
  Wire.beginTransmission(_addr);
  Wire.write(regAddr);
  Wire.write(data);
  return (Wire.endTransmission()==0);
}

bool HDC2080::setRate(uint8_t rate) {
  uint8_t byteReg;
  readReg(MEASUREMENT_RATE_CONFIG , &byteReg);
  if (rate==MANUAL){
    byteReg &= ~(7 << 4);
  }
  else if (rate==TWO_MINS){
    byteReg &= ~(3 << 5);
    byteReg |= (1<<4);
  }
  else if (rate==ONE_MINS) {
    byteReg &= ~(1 << 6);
    byteReg |= (1 << 5);
    byteReg &= ~(1 << 4);
  }
  else if (rate==TEN_SECONDS){
    byteReg &= ~(1 << 6);
    byteReg |= (3 << 4);
  }
  else if (rate==FIVE_SECONDS){
    byteReg |= (1 << 6);
    byteReg &= ~(3 << 4);
  }
  else if (rate==ONE_HZ){
    byteReg |= (1 << 6);
    byteReg &= ~(1 << 5);
    byteReg |= (1 << 4);
  }
  else if (rate==TWO_HZ){
    byteReg |= (3 << 5);
    byteReg &= ~(1 <<4);
  }
  else if (rate==FIVE_HZ){
    byteReg |= (7 << 4);
  }
  else {
    byteReg &= ~(7 << 4);
  }
  return writeReg(MEASUREMENT_RATE_CONFIG , byteReg);

}

bool HDC2080::setMeasurementMode(uint8_t mode) {
  uint8_t byteReg;
  readReg(MEASUREMENT_CONFIGURATION, &byteReg);
  if (mode==TEMP_AND_HUMIDITY){
    byteReg |= (1 << 1);
    byteReg &= ~(1 << 2);
  }
  else {
    byteReg &= ~(3 << 1);
  }
  return writeReg(MEASUREMENT_CONFIGURATION, byteReg);

}

bool HDC2080::triggerMeasurement(bool status){
  uint8_t byteReg;
  readReg(MEASUREMENT_CONFIGURATION, &byteReg);
  if (status) {
    byteReg |= 1;
  }
  else {
    byteReg &= 0;
  }
  return writeReg(MEASUREMENT_CONFIGURATION, byteReg);

}

float HDC2080::readTemp() {
  uint8_t byteLow, byteHigh;
  if (!readReg(TEMP_LOW, &byteLow)) {
    return 0;
  }
  if (!readReg(TEMP_HIGH, &byteHigh)) {
    return 0;
  }

  uint16_t  temp = ((uint16_t)byteHigh << 8) | byteLow;
  float temperature = temp;
  temperature = ((temperature * 165.0f )/65536.0f) - 40.5f;
  return temperature;
}

float HDC2080::readHumidity() {
  uint8_t byteLow, byteHigh;
  if (!readReg(TEMP_LOW, &byteLow)) {
    return 0;
  }
  if (!readReg(TEMP_HIGH, &byteHigh)) {
    return 0;
  }

  uint16_t  humd = ((uint16_t)byteHigh << 8) | byteLow;
  float humidity = humd;
  humidity = (humidity/65536.0f)*100.0f;
  return humidity;
 }
