#include <config.h>
#include <includes/comm.h>
#include <includes/dc_motor.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Comm arduino2;
char buff[16];

void setup() {
    // put your setup code here, to run once:
    arduino2.set_baud(115200);

    lcd.init();
    lcd.backlight();

    pinMode(A0, INPUT);
    pinMode(A1, INPUT);
    pinMode(A2, INPUT);
    pinMode(A3, INPUT);

    lcd.setCursor(0, 0);
    lcd.print("Waiting for handshake");

    arduino2.wait_handshake();

    lcd.clear();
}

void loop() {
    // put your main code here, to run repeatedly:
    int v1 = analogRead(A0);
    int v2 = analogRead(A1);
    int v3 = analogRead(A2);
    int v4 = analogRead(A3);

    v1 = map(v1, 0, 1023, 0, 255);
    v2 = map(v2, 0, 1023, 0, 255);
    v3 = map(v3, 0, 1023, 0, 255);
    v4 = map(v4, 0, 1023, 0, 255);

    lcd.setCursor(0, 0);
    snprintf(buff, sizeof(buff), "%3d", v1);
    lcd.print(buff);

    lcd.setCursor(0, 1);
    snprintf(buff, sizeof(buff), "%3d", v2);
    lcd.print(buff);

    lcd.setCursor(5, 0);
    snprintf(buff, sizeof(buff), "%3d", v3);
    lcd.print(buff);

    lcd.setCursor(5, 1);
    snprintf(buff, sizeof(buff), "%3d", v4);
    lcd.print(buff);

    MotorDataMulti m = {
        {v1, false},
        {v2, false},
        {v3, false},
        {v4, false}
    };

    arduino2.send_data(m);
}