#pragma once
#include <stdint.h>

#define ADDR_ACCEL 0x6A // Endereço I2C do LSM9DS1 (Accel/Gyro)

struct IMUData {
    float x;
    float y;
    float z;
};
class AcelerometroHAL {
public:
    AcelerometroHAL();
    ~AcelerometroHAL();
    bool init();
    IMUData readAccel();
private:
    int i2c_fd;
    bool openI2C();
    bool configureSensors();
    bool writeByte(uint8_t address, uint8_t reg, uint8_t value);
    bool readBlock(uint8_t address, uint8_t reg, uint8_t* buffer, int length);
};
