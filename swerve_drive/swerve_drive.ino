#define EN_PIN                  13
#define S1_STEP_PIN             2
#define S1_DIR_PIN              3
#define S2_STEP_PIN             4
#define S2_DIR_PIN              5

#define STEPPER_FULL_STEP       200
#define MICROSTEPPING           16


class Stepper {
public:
    Stepper() {}

    void init(int step_pin, int dir_pin, int en_pin) {
        p_step_pin = step_pin;
        p_dir_pin = dir_pin;
        p_en_pin = en_pin;

        pinMode(step_pin, OUTPUT);
        pinMode(dir_pin, OUTPUT);
        pinMode(en_pin, OUTPUT);

        p_prev_time = micros();
    }

    void enable() {
        digitalWrite(p_en_pin, LOW);
    }

    void disable() {
        digitalWrite(p_en_pin, HIGH);
    }

    void move(int angle) {
        int32_t target_step = ((int32_t)STEPPER_FULL_STEP * MICROSTEPPING * angle) / 360;
        if(target_step == p_step_now) return;

        bool dir = target_step > p_step_now;
        digitalWrite(p_dir_pin, dir);

        unsigned long now = micros();

        if(now - p_prev_time >= 1) {
            bool prev_s = p_step_state;
            p_step_state = !p_step_state;
            bool now_s = p_step_state;

            digitalWrite(p_step_pin, p_step_state);

            if(prev_s > now_s)
                if(dir) p_step_now++;
                else    p_step_now--;

            p_prev_time = now;
        }
    }

private:
    int p_step_pin, p_dir_pin, p_en_pin;
    unsigned long p_prev_time;
    long p_step_now = 0;
    bool p_step_state = false;
};


class DCMotor {
public:
    DCMotor() {}

    void init(int pwm_pin, int in_a_pin, int in_b_pin) {
        p_pwm_pin = pwm_pin;
        p_in_a_pin = in_a_pin;
        p_in_b_pin = in_b_pin;

        pinMode(pwm_pin, OUTPUT);
        pinMode(in_a_pin, OUTPUT);
        pinMode(in_b_pin, OUTPUT);
    }

    void move(int pwm) {
        bool dir = pwm > 0;
        
        digitalWrite(p_in_a_pin, dir);
        digitalWrite(p_in_b_pin, !dir);
        analogWrite(p_pwm_pin, pwm);
    }

private:
    int p_pwm_pin, p_in_a_pin, p_in_b_pin;
};


Stepper stp1;
Stepper stp2;

int angles_1[] = {0, 20, -50, 60, -30, 0};
int angles_2[] = {0, -30, 45, -60, 40, 0};
int idx = 0;

unsigned long prev_time;

int get_angle(int start, int target, float pos) {
    pos = constrain(pos, 0.0f, 1.0f);
    return start + (target - start) * pos;
}

void setup() {
    // put your setup code here, to run once:
    stp1.init(S1_STEP_PIN, S1_DIR_PIN, EN_PIN);
    stp2.init(S2_STEP_PIN, S2_DIR_PIN, EN_PIN);

    stp1.enable();

    Serial.begin(9600);
    prev_time = millis();
}

void loop() {
    // put your main code here, to run repeatedly:
    unsigned long now = millis();
    unsigned long elapsed = now - prev_time;

    const unsigned long t_target = 3000;
    int ang1 = get_angle(angles_1[idx], angles_1[idx+1], (float)elapsed / t_target);
    int ang2 = get_angle(angles_2[idx], angles_2[idx+1], (float)elapsed / t_target);

    stp1.move(ang1);
    stp2.move(ang2);

    if(elapsed >= t_target) {
        idx++;
        if(idx > 4) idx = 0;

        prev_time = now;
    }
}