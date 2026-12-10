#ifndef STEPPER_H
#define STEPPER_H

#include <Arduino.h>

#include "../config.h"

class Stepper
{
public:
    Stepper();

    void init(int step_pin, int dir_pin, int en_pin);
    void enable();
    void disable();
    void move(int angle);

private:
    int p_step_pin, p_dir_pin, p_en_pin;
    unsigned long p_prev_time;
    long p_step_now = 0;
    bool p_step_state = false;
};

#endif