#ifndef HC_SR04_H
#define HC_SR04_H

#include <Arduino.h>

#include "../config.h"

struct HC_SR04
{
    uint8_t trig_pin;
    uint8_t echo_pin;

    volatile bool echo_mode;
    volatile bool is_valid;

    volatile unsigned long echo_up_time;
    volatile unsigned long echo_dur;

    portMUX_TYPE hc_mux;

    bool requested;
    unsigned long last_requested;

    float distance;
    bool is_timeout;
};

void init_hc(uint8_t trig_pin, uint8_t echo_pin, HC_SR04 &hc, void (*isr)());
int read_hc(HC_SR04 &hc);

#endif