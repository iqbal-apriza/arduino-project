#include "includes/config.h"
#include "includes/dc_motor.h"
#include "includes/stepper.h"

Stepper stp1, stp2;
DCMotor mot1, mot2;

int angles_1[] = {0, 20, -50, 60, -30, 0};
int angles_2[] = {0, -30, 45, -60, 40, 0};
int idx = 0;

unsigned long prev_time;

int get_angle(int start, int target, float pos)
{
    pos = constrain(pos, 0.0f, 1.0f);
    return start + (target - start) * pos;
}

void setup()
{
    // put your setup code here, to run once:
    stp1.init(S1_STEP_PIN, S1_DIR_PIN, EN_PIN);
    stp2.init(S2_STEP_PIN, S2_DIR_PIN, EN_PIN);

    mot1.init(PWM_1, IN_1A, IN_1B);
    mot2.init(PWM_2, IN_2A, IN_2B);

    stp1.enable();

    Serial.begin(9600);
    prev_time = millis();
}

void loop()
{
    // put your main code here, to run repeatedly:
    unsigned long now = millis();
    unsigned long elapsed = now - prev_time;

    const unsigned long t_target = 3000;
    int ang1 = get_angle(angles_1[idx], angles_1[idx + 1], (float)elapsed / t_target);
    int ang2 = get_angle(angles_2[idx], angles_2[idx + 1], (float)elapsed / t_target);

    stp1.move(ang1);
    stp2.move(ang2);

    mot1.move(100);
    mot2.move(50);

    if (elapsed >= t_target)
    {
        idx++;
        if (idx > 4)
            idx = 0;

        prev_time = now;
    }
}