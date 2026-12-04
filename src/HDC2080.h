#include <Arduino.h>
#include <Wire.h>

// Auto Measurement Mode configuration
#define MANUAL 0
#define TWO_MINS 1
#define ONE_MINS 2
#define TEN_SECONDS 3
#define FIVE_SECONDS 4
#define ONE_HZ 5
#define TWO_HZ 6
#define FIVE_HZ 7

// Measurement configuration
#define TEMP_AND_HUMIDITY 0
#define TEMP_ONLY 1

// Measurement trigger 
#define OFF 0
#define ON 1

class HDC2080 {
  public:
    HDC2080(uint8_t addr);
    void begin(int SDA_PIN, int SDL_PIN);
    bool setMeasurementMode(uint8_t mode);
    bool setRate(uint8_t rate);
    bool triggerMeasurement(bool status);
    float readTemp();
    float readHumidity();
  private: 
    uint8_t _addr;
    bool readReg(uint8_t regAddr, uint8_t *data);
    bool writeReg(uint8_t readReg, uint8_t data);
};
