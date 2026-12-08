#ifndef DC_MOTOR_H
#define DC_MOTOR_H

#include <Arduino.h>
#include "../includes/config.h"

struct MotorData
{
    uint8_t pwm;
    bool dir;
};

struct MotorDataMulti
{
    MotorData mot1;
    MotorData mot2;
    MotorData mot3;
    MotorData mot4;
};

class DCMotor
{
public:
    DCMotor();
    ~DCMotor();

    void init(int pwm_pin, int in_a_pin, int in_b_pin);
    void map_pwm_speed(float *pwm_map, float *speed_map, size_t size);

    void move(int pwm);
    void move(MotorData &m);
    void move_with_map(float speed);

private:
    int p_pwm_pin, p_in_a_pin, p_in_b_pin;
    float *p_pwm_map, *p_speed_map;
    size_t p_map_size;
};

#endif