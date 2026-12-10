#ifndef MPU_6050_H
#define MPU_6050_H

#include <Arduino.h>
#include <MPU6050.h>

#include "../config.h"
#include "i2c_mux.h"

struct MobileMPU
{
    MPU6050 sensor;
    I2C_Dev i2c_id;

    float yaw;
    float gyro_sensitivity;
    int16_t offset;

    unsigned long last_read;

    MobileMPU(I2C_Dev id)
    {
        i2c_id = id;
    }
};

bool mpu_init(MobileMPU &mpu, I2C_Multiplexer &mux);
void mpu_calibrate(MobileMPU &mpu, I2C_Multiplexer &mux);
void mpu_get_gyro_sensitivity(MobileMPU &m, I2C_Multiplexer &mux);
void mpu_read(MobileMPU &m, I2C_Multiplexer &mux);

#endif