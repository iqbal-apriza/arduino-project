#include "../inc/mpu_6050.h"

bool mpu_init(MobileMPU &mpu, I2C_Multiplexer &mux)
{
    if (mux.get_active_device() != mpu.i2c_id)
        mux.switch_device(mpu.i2c_id);

    mpu.sensor.initialize();

    if (!mpu.sensor.testConnection())
        return false;

    mpu.sensor.setFullScaleGyroRange(MPU6050_GYRO_FS_250);
    mpu.sensor.setDLPFMode(MPU6050_DLPF_BW_20);
    mpu.sensor.setRate(4);

    mpu.last_read = millis();
    mpu.yaw = 0;

    return true;
}

void mpu_calibrate(MobileMPU &mpu, I2C_Multiplexer &mux)
{
    if (mux.get_active_device() != mpu.i2c_id)
        mux.switch_device(mpu.i2c_id);

    int64_t sum = 0;
    for (int i = 0; i < MPU_CALIB_SAMPLES; i++)
    {
        sum += mpu.sensor.getRotationZ();
        delay(5);
    }

    mpu.offset = sum / MPU_CALIB_SAMPLES;
}

void mpu_get_gyro_sensitivity(MobileMPU &m, I2C_Multiplexer &mux)
{
    if (mux.get_active_device() != m.i2c_id)
        mux.switch_device(m.i2c_id);

    switch (m.sensor.getFullScaleGyroRange())
    {
    case MPU6050_GYRO_FS_250:
        m.gyro_sensitivity = 131.0f;
        break;

    case MPU6050_GYRO_FS_500:
        m.gyro_sensitivity = 65.5f;
        break;

    case MPU6050_GYRO_FS_1000:
        m.gyro_sensitivity = 32.8f;
        break;

    case MPU6050_GYRO_FS_2000:
        m.gyro_sensitivity = 16.4f;
        break;

    default:
        m.gyro_sensitivity = 0.0f;
    }
}

void mpu_read(MobileMPU &m, I2C_Multiplexer &mux)
{
    if (mux.get_active_device() != m.i2c_id)
        mux.switch_device(m.i2c_id);

    unsigned long now = millis();
    float dt = static_cast<float>(now - m.last_read) / 1000.0f;

    int16_t gz_raw = m.sensor.getRotationZ();
    gz_raw -= m.offset;

    float gz = gz_raw / m.gyro_sensitivity;
    if (fabs(gz) < MPU_CUTOFF_GYRO)
        gz = 0.0f;

    m.yaw += gz * dt;
    m.last_read = now;
}