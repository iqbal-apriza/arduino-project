#include "../inc/hc_sr04.h"

void init_hc(uint8_t trig_pin, uint8_t echo_pin, HC_SR04 &hc, void (*isr)())
{
    hc.trig_pin = trig_pin;
    hc.echo_pin = echo_pin;

    pinMode(trig_pin, OUTPUT);
    pinMode(echo_pin, INPUT);

    attachInterrupt(digitalPinToInterrupt(echo_pin), isr, CHANGE);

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