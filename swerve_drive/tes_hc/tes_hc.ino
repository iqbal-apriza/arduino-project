#define HC_TRIG 2
#define HC_ECHO 3

#define HC_TIMEOUT 50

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

HC_SR04 hc1;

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

        hc.is_valid = false;
        hc.requested = false;
        err = 0;
    }

    return err;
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

void setup()
{
    // put your setup code here, to run once:
    Serial.begin(115200);

    init_hc(HC_TRIG, HC_ECHO, hc1);
}

void loop()
{
    // put your main code here, to run repeatedly:
    read_hc(hc1);
    Serial.println(hc1.distance);

    delay(100);
}