#include "../includes/i2c_mux.h"

I2C_Multiplexer::I2C_Multiplexer(uint8_t addr)
{
    p_address = addr;
    p_active_ch = -1;
}

bool I2C_Multiplexer::switch_device(I2C_Dev dev)
{
    uint8_t ch = static_cast<uint8_t>(dev);

    if (ch > 7)
        return false;

    Wire.beginTransmission(p_address);
    Wire.write(1 << ch);

    if (Wire.endTransmission() != 0)
        return false;

    p_active_ch = ch;
    return true;
}

bool I2C_Multiplexer::deselect_all()
{
    Wire.beginTransmission(p_address);
    Wire.write(0);

    if (Wire.endTransmission() != 0)
        return false;

    p_active_ch = -1;
    return true;
}

int8_t I2C_Multiplexer::get_active_device()
{
    return p_active_ch;
}