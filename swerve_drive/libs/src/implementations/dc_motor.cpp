#include "../includes/dc_motor.h"

DCMotor::DCMotor()
{
    p_pwm_map = nullptr;
    p_speed_map = nullptr;
    p_map_size = 0;
}

DCMotor::~DCMotor()
{
    if (p_pwm_map != nullptr)
        delete[] p_pwm_map;

    if (p_speed_map != nullptr)
        delete[] p_speed_map;
}

void DCMotor::init(int pwm_pin, int in_a_pin, int in_b_pin)
{
    p_pwm_pin = pwm_pin;
    p_in_a_pin = in_a_pin;
    p_in_b_pin = in_b_pin;

    pinMode(pwm_pin, OUTPUT);
    pinMode(in_a_pin, OUTPUT);
    pinMode(in_b_pin, OUTPUT);
}

void DCMotor::map_pwm_speed(float *pwm_map, float *speed_map, size_t size)
{
    p_map_size = size;

    delete[] p_pwm_map, p_speed_map;
    p_pwm_map = new float[size];
    p_speed_map = new float[size];

    for (size_t i = 0; i < size; i++)
    {
        p_pwm_map[i] = pwm_map[i];
        p_speed_map[i] = speed_map[i];
    }
}

void DCMotor::move(int pwm)
{
    bool dir = pwm > 0;

    digitalWrite(p_in_a_pin, dir);
    digitalWrite(p_in_b_pin, !dir);
    analogWrite(p_pwm_pin, pwm);
}

void DCMotor::move(MotorData &m)
{
    digitalWrite(p_in_a_pin, m.dir);
    digitalWrite(p_in_a_pin, !m.dir);
    analogWrite(p_pwm_pin, m.pwm);
}

void DCMotor::move_with_map(float speed)
{
    if (p_pwm_map == nullptr || p_speed_map == nullptr)
        return;

    int pwm_out;

    if (speed <= p_speed_map[0])
        pwm_out = p_pwm_map[0];
    if (speed >= p_speed_map[p_map_size - 1])
        pwm_out = p_pwm_map[p_map_size - 1];

    for (size_t i = 0; i < p_map_size - 1; i++)
    {
        if (speed >= p_speed_map[i] && speed <= p_speed_map[i + 1])
        {
            float slope = (p_pwm_map[i + 1] - p_pwm_map[i]) / (p_speed_map[i + 1] - p_speed_map[i]);
            pwm_out = p_pwm_map[i] + slope * (speed - p_speed_map[i]);
        }
    }

    bool dir = speed > 0;

    digitalWrite(p_in_a_pin, dir);
    digitalWrite(p_in_b_pin, !dir);
    analogWrite(p_pwm_pin, pwm_out);
}