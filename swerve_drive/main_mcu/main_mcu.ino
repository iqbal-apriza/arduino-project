#include "config.h"

#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <MPU6050.h>
#include <VL53L0X.h>

#include "inc/comm.h"
#include "inc/stepper.h"
#include "inc/i2c_mux.h"
#include "inc/hc_sr04.h"
#include "inc/mpu_6050.h"
#include "inc/tof_vl53l0x.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);
I2C_Multiplexer mux(PCA9548A_ADDR);
MobileMPU mpu(I2C_MPU);

TOF tof_front(I2C_TOF_FRONT), tof_left(I2C_TOF_LEFT), tof_right(I2C_TOF_RIGHT);
HC_SR04 hc_rear;

Stepper stepper1, stepper2, stepper3, stepper4;

// Comm esp_motor(&Serial1);

void wait_for_command()
{
    while (Serial.available())
        Serial.read();

    while (!Serial.available())
    {
        Serial.println("Send any character to start");
        delay(1000);
    }

    while (Serial.available())
        Serial.read();
}

static void IRAM_ATTR echo_ISR()
{
    unsigned long now = micros();

    portENTER_CRITICAL_ISR(&hc_rear.hc_mux);

    if (!hc_rear.echo_mode)
    {
        hc_rear.is_valid = false;
        hc_rear.echo_up_time = now;
        hc_rear.echo_mode = true;
    }

    else
    {
        hc_rear.echo_dur = now - hc_rear.echo_up_time;
        hc_rear.is_valid = true;
        hc_rear.echo_mode = false;
    }

    portEXIT_CRITICAL_ISR(&hc_rear.hc_mux);
}

void setup()
{
    // put your setup code here, to run once:

    Serial.begin(115200);
    wait_for_command();

    Serial.println("Running setup...");

    Wire.begin();

    if (!tof_init(tof_front, mux))
    {
        Serial.println("Failed to initialize front TOF");
        while (1)
            ;
    }

    if (!tof_init(tof_left, mux))
    {
        Serial.println("Failed to initialize left TOF");
        while (1)
            ;
    }

    if (!tof_init(tof_right, mux))
    {
        Serial.println("Failed to initialize right TOF");
        while (1)
            ;
    }

    if (!mpu_init(mpu, mux))
    {
        Serial.println("MPU6050 connection failed");
        while (1)
            ;
    }

    Serial.println("Calibrating MPU, leave MPU stay still");

    delay(100);
    mpu_calibrate(mpu, mux);
    mpu_get_gyro_sensitivity(mpu, mux);

    Serial.print("MPU calibrate successfully. Offset: "); Serial.println(mpu.offset);

    init_hc(HC_TRIG_PIN, HC_ECHO_PIN, hc_rear, echo_ISR);

    stepper1.init(S1_STEP_PIN, S1_DIR_PIN, EN_PIN);
    stepper2.init(S2_STEP_PIN, S2_DIR_PIN, EN_PIN);
    stepper3.init(S3_STEP_PIN, S3_DIR_PIN, EN_PIN);
    stepper4.init(S4_STEP_PIN, S4_DIR_PIN, EN_PIN);

    stepper1.enable();

    Serial.println("Setup finished successfully");
}

void loop()
{
    // put your main code here, to run repeatedly:

    tof_read_distance(tof_front, mux);
    tof_read_distance(tof_left, mux);
    tof_read_distance(tof_right, mux);
    read_hc(hc_rear);

    mpu_read(mpu, mux);

    Serial.print("TD  ");
    if (tof_front.is_timeout)
    {
        Serial.print("Inf");
    }
    else
    {
        Serial.print(tof_front.distance);
        Serial.print(" cm");
    }

    Serial.print("    ");

    Serial.print("TKi ");
    if (tof_left.is_timeout)
    {
        Serial.print("Inf");
    }
    else
    {
        Serial.print(tof_left.distance);
        Serial.print(" cm");
    }

    Serial.print("    ");

    Serial.print("TKa ");
    if (tof_right.is_timeout)
    {
        Serial.print("Inf");
    }
    else
    {
        Serial.print(tof_right.distance);
        Serial.print(" cm");
    }

    Serial.print("    ");

    Serial.print("HC  ");
    if (hc_rear.is_timeout)
    {
        Serial.print("Inf");
    }
    else
    {
        Serial.print(hc_rear.distance);
        Serial.print(" cm");
    }

    Serial.print("    ");

    Serial.print("MPU ");
    Serial.print(mpu.yaw);
    Serial.print(" deg");

    Serial.print("    ");
    Serial.println();

    // unsigned long now = millis();
    // unsigned long elapsed = now - prev_time;

    // const unsigned long t_target = 3000;
    // int ang1 = get_angle(angles_1[idx], angles_1[idx + 1], (float)elapsed / t_target);
    // int ang2 = get_angle(angles_2[idx], angles_2[idx + 1], (float)elapsed / t_target);

    // stepper1.move(ang1);
    // stepper2.move(ang2);

    // if (elapsed >= t_target)
    // {
    //     idx++;
    //     if (idx > 4)
    //         idx = 0;

    //     prev_time = now;
    // }

    // int v1 = analogRead(POT1);
    // int v2 = analogRead(POT2);
    // int v3 = analogRead(POT3);
    // int v4 = analogRead(POT4);

    // v1 = map(v1, 0, 1023, 0, 255);
    // v2 = map(v2, 0, 1023, 0, 255);
    // v3 = map(v3, 0, 1023, 0, 255);
    // v4 = map(v4, 0, 1023, 0, 255);

    // bool d1 = digitalRead(BTN1);
    // bool d2 = digitalRead(BTN2);
    // bool d3 = digitalRead(BTN3);
    // bool d4 = digitalRead(BTN4);

    // lcd.setCursor(0, 0);
    // snprintf(buff, sizeof(buff), "%3d", v1);
    // lcd.print(buff);

    // lcd.setCursor(0, 1);
    // snprintf(buff, sizeof(buff), "%3d", v2);
    // lcd.print(buff);

    // lcd.setCursor(5, 0);
    // snprintf(buff, sizeof(buff), "%3d", v3);
    // lcd.print(buff);

    // lcd.setCursor(5, 1);
    // snprintf(buff, sizeof(buff), "%3d", v4);
    // lcd.print(buff);

    // MotorDataMulti m = {
    //     {v1, d1},
    //     {v2, d2},
    //     {v3, d3},
    //     {v4, d4}
    // };

    // esp2.send_data(m);
}