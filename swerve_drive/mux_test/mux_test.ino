#include <Wire.h>

#define TCA_ADDRESS 0x70

void setup()
{
    Serial.begin(9600);
    Wire.begin();

    Serial.println("Testing TCA9548A...");

    Wire.beginTransmission(TCA_ADDRESS);

    byte error = Wire.endTransmission();

    if (error == 0)
    {
        Serial.println("TCA9548A detected!");
    }
    else
    {
        Serial.print("Communication failed. Error: ");
        Serial.println(error);
    }
}

void loop()
{
}