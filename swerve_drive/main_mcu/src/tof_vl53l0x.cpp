#include "../inc/tof_vl53l0x.h"

bool tof_init(TOF &t, I2C_Multiplexer &m)
{
    if (m.get_active_device() != t.i2c_id)
        m.switch_device(t.i2c_id);

    t.distance = -1;
    t.is_timeout = true;

    if (!t.sensor.init())
        return false;

    t.sensor.startContinuous(50);
    return true;
}

void tof_read_distance(TOF &t, I2C_Multiplexer &m)
{
    if (m.get_active_device() != t.i2c_id)
        m.switch_device(t.i2c_id);

    uint16_t distance = t.sensor.readRangeContinuousMillimeters();

    if (t.sensor.timeoutOccurred())
    {
        t.is_timeout = true;
        return;
    }

    t.distance = static_cast<float>(distance) / 10.0;
    t.is_timeout = false;
}