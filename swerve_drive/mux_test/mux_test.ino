#include <Wire.h>
#include <VL53L0X.h>

#include <config.h>
#include <includes/i2c_mux.h>

struct TOF
{
    VL53L0X sensor;
    I2C_Dev i2c_id;

    float distance;
    bool is_timeout;

    TOF(I2C_Dev id)
    {
        i2c_id = id;
    }
};

struct HC_SR04
{
    uint8_t trig_pin;
    uint8_t echo_pin;

    volatile bool echo_mode;
    volatile bool is_valid;

    volatile unsigned long echo_up_time;
    volatile unsigned long echo_dur;

    bool requested;
    unsigned long last_requested;

    float distance;
};

I2C_Multiplexer mux(PCA9548A_ADDR);

TOF tof_front(TOF_FRONT), tof_left(TOF_LEFT), tof_right(TOF_RIGHT);
HC_SR04 hc1;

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

static void echo_ISR()
{
    if (!hc1.echo_mode)
    {
        hc1.is_valid = false;
        hc1.echo_up_time = micros();
        hc1.echo_mode = true;
    }

    else
    {
        hc1.echo_dur = micros() - hc1.echo_up_time;
        hc1.is_valid = true;
        hc1.echo_mode = false;
    }
}

void init_hc(uint8_t trig_pin, uint8_t echo_pin, HC_SR04 &hc)
{
    hc.trig_pin = trig_pin;
    hc.echo_pin = echo_pin;

    pinMode(trig_pin, OUTPUT);
    pinMode(echo_pin, INPUT);

    attachInterrupt(digitalPinToInterrupt(echo_pin), echo_ISR, CHANGE);

    hc.is_valid = false;
    hc.echo_mode = 0;
    hc.requested = false;
}

int read_hc(HC_SR04 &hc)
{
    unsigned long now = millis();
    int err = 1;

    if (!hc.requested)
    {
        digitalWrite(hc.trig_pin, LOW);
        delayMicroseconds(2);

        digitalWrite(hc.trig_pin, HIGH);
        delayMicroseconds(10);
        digitalWrite(hc.trig_pin, LOW);

        hc.requested = true;
        hc.last_requested = now;
    }

    if (hc.requested && now - hc.last_requested >= HC_TIMEOUT)
    {
        hc.requested = false;
    }

    if (hc.is_valid)
    {
        long duration = hc.echo_dur;
        hc.distance = 347.0 * 0.5 * duration / 1e6;
        hc.distance *= 100.0;

        hc.is_valid = false;
        hc.requested = false;
        err = 0;
    }

    return err;
}

void setup()
{
    // put your setup code here, to run once:
    Serial.begin(115200);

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

    init_hc(HC_TRIG_PIN, HC_ECHO_PIN, hc1);
}

void loop()
{
    // put your main code here, to run repeatedly:

    tof_read_distance(tof_front, mux);
    tof_read_distance(tof_left, mux);
    tof_read_distance(tof_right, mux);

    if (tof_front.is_timeout)
    {
        Serial.print("Ranging timeout!");
    }
    else
    {
        Serial.print("Distance: ");
        Serial.print(tof_front.distance);
        Serial.print(" cm");
    }

    Serial.print("    ");

    if (tof_left.is_timeout)
    {
        Serial.print("Ranging timeout!");
    }
    else
    {
        Serial.print("Distance: ");
        Serial.print(tof_left.distance);
        Serial.print(" cm");
    }

    Serial.print("    ");

    if (tof_right.is_timeout)
    {
        Serial.print("Ranging timeout!");
    }
    else
    {
        Serial.print("Distance: ");
        Serial.print(tof_right.distance);
        Serial.print(" cm");
    }

    Serial.print("    ");

    read_hc(hc1);
    Serial.print("Distance: ");
    Serial.print(hc1.distance);
    Serial.print(" cm");

    Serial.print("    ");
    Serial.println();
}