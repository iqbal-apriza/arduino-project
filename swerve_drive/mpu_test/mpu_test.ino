#include "I2Cdev.h"
#include "MPU6050.h"
#include "Wire.h"

#define SDA_PIN             21
#define SCL_PIN             22

#define CALIB_SAMPLES       2000
#define CUTOFF              0.05

MPU6050 mpu;

int16_t offset;
float yaw = 0;

unsigned long prev_time;

float get_gyro_sensitivity(MPU6050 &m) {
    switch(m.getFullScaleGyroRange()) {
        case MPU6050_GYRO_FS_250:   return 131.0f;
        case MPU6050_GYRO_FS_500:   return 65.5f;
        case MPU6050_GYRO_FS_1000:  return 32.8f;
        case MPU6050_GYRO_FS_2000:  return 16.4f;
        default:                    return 0.0;
    }
}

void setup() {
    // put your setup code here, to run once:
    Serial.begin(115200);
    
    Wire.begin(SDA_PIN, SCL_PIN);

    mpu.initialize();
    mpu.setFullScaleGyroRange(MPU6050_GYRO_FS_250);
    mpu.setDLPFMode(MPU6050_DLPF_BW_20);
    mpu.setRate(4);

    int64_t sum = 0;
    for(int i = 0; i < CALIB_SAMPLES; i++) {
        sum += mpu.getRotationZ();
        delay(5);
    }

    offset = sum / CALIB_SAMPLES;
    prev_time = millis();
}

void loop() {
    // put your main code here, to run repeatedly:
    unsigned long now = millis();
    float dt = static_cast<float>(now - prev_time) / 1000.0f;

    int16_t gz_raw = mpu.getRotationZ();
    gz_raw -= offset;

    float gz = gz_raw / get_gyro_sensitivity(mpu);
    if(fabs(gz) < CUTOFF) gz = 0.0f;

    yaw += gz * dt;

    Serial.print(yaw); Serial.print(" "); Serial.println(offset);
    delay(50);

    prev_time = now;
}