#include "../inc/comm.h"

Comm::Comm(HardwareSerial *ser)
{
    p_ser = ser;
    reset_rx();
}

void Comm::set_baud(unsigned long baud)
{
    p_ser->begin(baud);
}

void Comm::wait_handshake()
{
    empty_buffer();
    while (!p_ser->available())
        ;

    p_ser->write("OK");
    empty_buffer();
}

void Comm::send_handshake()
{
    p_ser->flush();

    while (!p_ser->available())
    {
        p_ser->write(COMM_HANDSHAKE);
        delay(500);
    }
}

void Comm::send_data(MotorDataMulti &m)
{
    uint8_t TxData[8];

    TxData[0] = COMM_HEADER_1;
    TxData[1] = COMM_HEADER_2;

    TxData[2] = m.mot1.pwm & 0xFF;
    TxData[3] = m.mot2.pwm & 0xFF;
    TxData[4] = m.mot3.pwm & 0xFF;
    TxData[5] = m.mot4.pwm & 0xFF;

    TxData[6] = uint8_t(((m.mot4.dir & 0x1) << 3) | ((m.mot3.dir & 0x1) << 2) | ((m.mot2.dir & 0x1) << 1) | (m.mot1.dir & 0x1));

    int sum = 0;
    for (int i = 2; i < 7; i++)
        sum += TxData[i];

    TxData[7] = (~sum) & 0xFF;

    p_ser->write(TxData, sizeof(TxData));
}

int Comm::read_data(MotorDataMulti &m)
{
    read_serial();

    if (!p_packet_ready)
        return 1;

    m.mot1.pwm = (uint8_t)(p_payload[0] & 0xFF);
    m.mot2.pwm = (uint8_t)(p_payload[1] & 0xFF);
    m.mot3.pwm = (uint8_t)(p_payload[2] & 0xFF);
    m.mot4.pwm = (uint8_t)(p_payload[3] & 0xFF);

    m.mot1.dir = p_payload[4] & 0x01;
    m.mot2.dir = (p_payload[4] >> 1) & 0x01;
    m.mot3.dir = (p_payload[4] >> 2) & 0x01;
    m.mot4.dir = (p_payload[4] >> 3) & 0x01;

    reset_rx();

    return 0;
}

void Comm::empty_buffer()
{
    while (p_ser->available())
        p_ser->read();
}

void Comm::reset_rx()
{
    p_rx_state = FIND_H1;
    p_last_comm = millis();

    p_payload_idx = 0;
    p_checksum = 0;
    p_packet_ready = false;
}

void Comm::read_serial()
{
    if (millis() - p_last_comm > COMM_TIMEOUT)
    {
        if (p_rx_state != FIND_H1)
            reset_rx();
    }

    while (p_ser->available())
    {
        int v = p_ser->read();
        if (v < 0)
            break;

        uint8_t b = (uint8_t)v;
        p_last_comm = millis();

        switch (p_rx_state)
        {
        case FIND_H1:
        {
            if (b == COMM_HEADER_1)
                p_rx_state = FIND_H2;

            break;
        }

        case FIND_H2:
        {
            if (b == COMM_HEADER_2)
                p_rx_state = PAYLOAD;

            else if (b == COMM_HEADER_1)
                p_rx_state = FIND_H2;

            else
                p_rx_state = FIND_H1;

            break;
        }

        case PAYLOAD:
        {
            p_payload[p_payload_idx++] = b;
            p_checksum += b;

            if (p_payload_idx >= COMM_PAYLOAD_SIZE)
                p_rx_state = CHECKSUM;

            break;
        }

        case CHECKSUM:
        {
            uint8_t checksum_rx = b;
            uint8_t checksum_pay = (uint8_t)((~p_checksum) & 0xFF);

            if (checksum_rx == checksum_pay)
                p_packet_ready = true;

            p_rx_state = FIND_H1;
            break;
        }
        }
    }
}