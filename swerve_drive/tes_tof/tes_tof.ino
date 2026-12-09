#include <Wire.h>
#include <VL53L0X.h>

#define TOF_N_SENSOR 3

#define TOF_1_SHUT 7
#define TOF_2_SHUT 6
#define TOF_3_SHUT 5

#define HC_TR 2
#define HC_EC 3

#define HC_TIMEOUT 50

const uint8_t tof_address[TOF_N_SENSOR] = {0x30, 0x31, 0x32};
const uint8_t tof_shut_pin[TOF_N_SENSOR] = {TOF_1_SHUT, TOF_2_SHUT, TOF_3_SHUT};

VL53L0X sensor[TOF_N_SENSOR];

volatile bool echo_mode = false;
volatile bool is_valid = false;

volatile unsigned long echo_time;
volatile unsigned long echo_dur;

bool req;
unsigned long last_requested;

float dist_hc;

static void echo_ISR()
{
    if (!echo_mode)
    {
        is_valid = false;
        echo_time = micros();
        echo_mode = true;
    }

    else
    {
        echo_dur = micros() - echo_time;
        is_valid = true;
        echo_mode = false;
    }
}

int read_hc(float &dist)
{
    unsigned long now = millis();
    int err = 1;

    if (!req)
    {
        digitalWrite(HC_TR, LOW);
        delayMicroseconds(2);

        digitalWrite(HC_TR, HIGH);
        delayMicroseconds(10);
        digitalWrite(HC_TR, LOW);

        req = true;
        last_requested = now;
    }

    if (req && now - last_requested >= HC_TIMEOUT)
    {
        req = false;
    }

    if (is_valid)
    {
        long duration = echo_dur;
        dist = 347.0 * 0.5 * duration / 1e6;

        is_valid = false;
        req = false;
        err = 0;
    }
}

void setup()
{
    Serial.begin(115200);
    Wire.begin();

    for (int i = 0; i < TOF_N_SENSOR; i++)
    {
        pinMode(tof_shut_pin[i], OUTPUT);
        digitalWrite(tof_shut_pin[i], LOW);

        sensor[i].setTimeout(500);
    }

    for (int i = 0; i < TOF_N_SENSOR; i++)
    {
        digitalWrite(tof_shut_pin[i], HIGH);
        delay(10);

        Serial.print("Initialize TOF ");
        Serial.println(i);

        if (!sensor[i].init())
        {
            Serial.println("Failed to initialize VL53L0X");
            while (1)
                ;
        }

        Serial.println("VL53L0X initialized!");
        Serial.println();

        sensor[i].setAddress(tof_address[i]);
        sensor[i].startContinuous(50);
    }

    pinMode(HC_TR, OUTPUT);
    pinMode(HC_EC, INPUT);
    attachInterrupt(digitalPinToInterrupt(HC_EC), echo_ISR, CHANGE);

    req = false;
}

void loop()
{
    for (int i = 0; i < TOF_N_SENSOR; i++)
    {
        uint16_t distance = sensor[i].readRangeContinuousMillimeters();

        if (sensor[i].timeoutOccurred())
        {
            Serial.print("Ranging timeout!");
        }
        else
        {
            Serial.print("Distance: ");
            Serial.print(distance);
            Serial.print(" mm");
        }

        Serial.print("    ");

        delay(10);
    }

    read_hc(dist_hc);
    Serial.print("Distance: ");
    Serial.print(dist_hc);
    Serial.print(" mm");

    delay(100);

    Serial.println();
}