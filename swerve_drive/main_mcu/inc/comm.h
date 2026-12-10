#ifndef COMM_H
#define COMM_H

#include <Arduino.h>
#include <HardwareSerial.h>

#include "../config.h"

enum RxState
{
    FIND_H1,
    FIND_H2,
    PAYLOAD,
    CHECKSUM
};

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

class Comm
{
public:
    Comm(HardwareSerial *ser);

    void set_baud(unsigned long baud);
    void wait_handshake();
    void send_handshake();

    void send_data(MotorDataMulti &m);
    int read_data(MotorDataMulti &m);

private:
    bool p_packet_ready;
    RxState p_rx_state;
    unsigned long p_last_comm;

    uint8_t p_payload[COMM_PAYLOAD_SIZE];
    size_t p_payload_idx;
    int p_checksum;

    HardwareSerial *p_ser;

    void empty_buffer();
    void reset_rx();
    void read_serial();
};

#endif