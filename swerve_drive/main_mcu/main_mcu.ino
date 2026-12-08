#include <config.h>

#include <includes/comm.h>
#include <includes/dc_motor.h>
#include <includes/stepper.h>

#include <LiquidCrystal_I2C.h>

const int POT1 = A0;
const int POT2 = A1;
const int POT3 = A2;
const int POT4 = A3;

const int BTN1 = 12;
const int BTN2 = 11;
const int BTN3 = 10;
const int BTN4 = 9;

LiquidCrystal_I2C lcd(0x27, 16, 2);

Stepper stepper1, stepper2, stepper3, stepper4;
Comm esp2;

char buff[16];

void setup() {
    // put your setup code here, to run once:
    stepper1.init(S1_STEP_PIN, S1_DIR_PIN, EN_PIN);
    stepper2.init(S2_STEP_PIN, S2_DIR_PIN, EN_PIN);

    pinMode(POT1, INPUT);
    pinMode(POT2, INPUT);
    pinMode(POT3, INPUT);
    pinMode(POT4, INPUT);

    pinMode(BTN1, INPUT_PULLUP);
    pinMode(BTN2, INPUT_PULLUP);
    pinMode(BTN3, INPUT_PULLUP);
    pinMode(BTN4, INPUT_PULLUP);

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Send Handshake");

    esp2.set_baud(115200);
    esp2.send_handshake();

    lcd.clear();
}

void loop() {
    // put your main code here, to run repeatedly:
    int v1 = analogRead(POT1);
    int v2 = analogRead(POT2);
    int v3 = analogRead(POT3);
    int v4 = analogRead(POT4);

    v1 = map(v1, 0, 1023, 0, 255);
    v2 = map(v2, 0, 1023, 0, 255);
    v3 = map(v3, 0, 1023, 0, 255);
    v4 = map(v4, 0, 1023, 0, 255);

    bool d1 = digitalRead(BTN1);
    bool d2 = digitalRead(BTN2);
    bool d3 = digitalRead(BTN3);
    bool d4 = digitalRead(BTN4);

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
        {v1, d1},
        {v2, d2},
        {v3, d3},
        {v4, d4}
    };

    esp2.send_data(m);
}