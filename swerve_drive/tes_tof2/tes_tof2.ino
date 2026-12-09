#include <Wire.h>

#define TOF_ADDRESS 0x29

uint8_t readRegister(uint8_t reg)
{
    Wire.beginTransmission(TOF_ADDRESS);
    Wire.write(reg);

    uint8_t status = Wire.endTransmission(false);

    if (status != 0)
    {
        return 0xFF;
    }

    uint8_t received = Wire.requestFrom(
        (uint8_t)TOF_ADDRESS,
        (uint8_t)1);

    if (received != 1)
    {
        return 0xFF;
    }

    return Wire.read();
}

void setup()
{
    Serial.begin(115200);
    Wire.begin();

    delay(100);

    Serial.println("VL53L0X Register Test");
    Serial.println("---------------------");
}

void loop()
{
    uint8_t model = readRegister(0xC0);
    uint8_t type = readRegister(0xC1);
    uint8_t rev = readRegister(0xC2);

    Serial.print("MODEL_ID: 0x");
    Serial.print(model, HEX);

    Serial.print(" | MODULE_TYPE: 0x");
    Serial.print(type, HEX);

    Serial.print(" | REVISION_ID: 0x");
    Serial.println(rev, HEX);

    delay(500);
}
