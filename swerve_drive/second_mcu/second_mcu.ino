#include <config.h>

#include <includes/comm.h>
#include <includes/dc_motor.h>

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

DCMotor motor1, motor2, motor3, motor4;
Comm arduino1;

MotorDataMulti m = {0};
char buff[16];

void setup() {
    // put your setup code here, to run once:
    motor1.init(M1_PWM, M1_INA, M1_INB);
    motor2.init(M2_PWM, M2_INA, M2_INB);

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Wait Handshake");

    arduino1.set_baud(115200);
    arduino1.wait_handshake();

    lcd.clear();
}

void loop() {
    // put your main code here, to run repeatedly:
    arduino1.read_data(m);

    lcd.setCursor(0, 0);
    snprintf(buff, sizeof(buff), "%3d", m.mot1.pwm);
    lcd.print(buff);

    lcd.setCursor(3, 0);
    lcd.print(m.mot1.dir);

    lcd.setCursor(0, 1);
    snprintf(buff, sizeof(buff), "%3d", m.mot2.pwm);
    lcd.print(buff);

    lcd.setCursor(3, 1);
    lcd.print(m.mot2.dir);

    lcd.setCursor(5, 0);
    snprintf(buff, sizeof(buff), "%3d", m.mot3.pwm);
    lcd.print(buff);

    lcd.setCursor(5, 1);
    snprintf(buff, sizeof(buff), "%3d", m.mot4.pwm);
    lcd.print(buff);

    motor1.move(m.mot1);
    motor2.move(m.mot2);
    motor3.move(m.mot3);
    motor4.move(m.mot4);
}