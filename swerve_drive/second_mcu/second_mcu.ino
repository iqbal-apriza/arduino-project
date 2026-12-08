#include <config.h>
#include <comm.h>
#include <dc_motor.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Comm arduino1;
MotorDataMulti m = {0};
char buff[16];

void setup() {
    // put your setup code here, to run once:
    arduino1.set_baud(115200);

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Sending handshake");

    arduino1.send_handshake();

    lcd.clear();
}

void loop() {
    // put your main code here, to run repeatedly:
    arduino1.read_data(m);

    lcd.setCursor(0, 0);
    snprintf(buff, sizeof(buff), "%3d", m.mot1.pwm);
    lcd.print(buff);

    lcd.setCursor(0, 1);
    snprintf(buff, sizeof(buff), "%3d", m.mot2.pwm);
    lcd.print(buff);

    lcd.setCursor(5, 0);
    snprintf(buff, sizeof(buff), "%3d", m.mot3.pwm);
    lcd.print(buff);

    lcd.setCursor(5, 1);
    snprintf(buff, sizeof(buff), "%3d", m.mot4.pwm);
    lcd.print(buff);
}