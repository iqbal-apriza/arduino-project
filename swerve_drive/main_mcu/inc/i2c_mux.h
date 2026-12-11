#ifndef I2C_MUX_H
#define I2C_MUX_H

#include <Arduino.h>
#include <Wire.h>

#include "../config.h"

enum I2C_Dev
{
    I2C_TOF_FRONT,
    I2C_TOF_LEFT,
    I2C_TOF_RIGHT,
    I2C_MPU,
    I2C_LCD
};

class I2C_Multiplexer
{
public:
    I2C_Multiplexer(uint8_t addr);

    bool switch_device(I2C_Dev dev);
    bool deselect_all();

    int8_t get_active_device();

private:
    uint8_t p_address;
    int8_t p_active_ch;
};

#endif