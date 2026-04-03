#include "AcelerometroHAL.h"
#include <cmath>
#include <fcntl.h>
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include <linux/i2c-dev.h>

AcelerometroHAL::AcelerometroHAL() : i2c_fd(-1) {}

AcelerometroHAL::~AcelerometroHAL() {
    if (i2c_fd >= 0)
        close(i2c_fd);
}

bool AcelerometroHAL::openI2C() {
    if (i2c_fd >= 0)
        return true;
    i2c_fd = open("/dev/i2c-1", O_RDWR);
    if (i2c_fd < 0) {
        std::cerr << "Failed to open /dev/i2c-1" << std::endl;
        return false;
    }
    return true;
}

bool AcelerometroHAL::init() {
    if (!openI2C())
        return false;
    return configureSensors();
}

bool AcelerometroHAL::configureSensors() {
    writeByte(ADDR_ACCEL, 0x10, 0x68);
    writeByte(ADDR_ACCEL, 0x20, 0x60);
    return true;
}

bool AcelerometroHAL::writeByte(uint8_t address, uint8_t reg, uint8_t value) {
    if (ioctl(i2c_fd, I2C_SLAVE, address) < 0)
        return false;
    uint8_t buf[2] = {reg, value};
    return write(i2c_fd, buf, 2) == 2;
}

bool AcelerometroHAL::readBlock(uint8_t address, uint8_t reg, uint8_t *buffer, int length) {
    if (ioctl(i2c_fd, I2C_SLAVE, address) < 0)
        return false;
    // For many sensors, setting MSB of register enables auto-increment
    uint8_t reg_cmd = reg | 0x80;
    write(i2c_fd, &reg_cmd, 1);
    return read(i2c_fd, buffer, length) == length;
}

IMUData AcelerometroHAL::readAccel() {
    uint8_t buf[6];
    if (!readBlock(ADDR_ACCEL, 0x28, buf, 6)) {
        std::cerr << "Failed to read accelerometer\n";
        return {0, 0, 0};
    }
    int16_t x = (int16_t)(buf[0] | (buf[1] << 8));
    int16_t y = (int16_t)(buf[2] | (buf[3] << 8));
    int16_t z = (int16_t)(buf[4] | (buf[5] << 8));
    return {x * 0.061f / 1000.0f, y * 0.061f / 1000.0f, z * 0.061f / 1000.0f};
}
