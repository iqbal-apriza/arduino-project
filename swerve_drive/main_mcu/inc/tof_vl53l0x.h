#ifndef TOF_VL53L0X_H
#define TOF_VL53L0X_H

#include <Arduino.h>
#include <VL53L0X.h>

#include "../config.h"
#include "i2c_mux.h"

struct TOF
{
    VL53L0X sensor;
    I2C_Dev i2c_id;

    float distance;
    bool is_timeout;

    TOF(I2C_Dev id)
    {
        i2c_id = id;
    }
};

bool tof_init(TOF &t, I2C_Multiplexer &m);
void tof_read_distance(TOF &t, I2C_Multiplexer &m);

#endif