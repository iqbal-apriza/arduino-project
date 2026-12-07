#include "../includes/stepper.h"

Stepper::Stepper() {}

void Stepper::init(int step_pin, int dir_pin, int en_pin)
{
    p_step_pin = step_pin;
    p_dir_pin = dir_pin;
    p_en_pin = en_pin;

    pinMode(step_pin, OUTPUT);
    pinMode(dir_pin, OUTPUT);
    pinMode(en_pin, OUTPUT);

    p_prev_time = micros();
}

void Stepper::enable()
{
    digitalWrite(p_en_pin, LOW);
}

void Stepper::disable()
{
    digitalWrite(p_en_pin, HIGH);
}

void Stepper::move(int angle)
{
    int32_t target_step = ((int32_t)STEPPER_FULL_STEP * MICROSTEPPING * angle) / 360;
    if (target_step == p_step_now)
        return;

    bool dir = target_step > p_step_now;
    digitalWrite(p_dir_pin, dir);

    unsigned long now = micros();

    if (now - p_prev_time >= 1)
    {
        bool prev_s = p_step_state;
        p_step_state = !p_step_state;
        bool now_s = p_step_state;

        digitalWrite(p_step_pin, p_step_state);

        if (prev_s > now_s)
            if (dir)
                p_step_now++;
            else
                p_step_now--;

        p_prev_time = now;
    }
}