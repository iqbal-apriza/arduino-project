#define COMM_HANDSHAKE      0xAA
#define COMM_OK             0xBB

#define COMM_HEADER_1       0xFA
#define COMM_HEADER_2       0XFB
#define COMM_MAX_PAYLOAD    16

#define COMM_TIMEOUT        500

enum RxState
{
    FIND_H1,
    FIND_H2,
    DAT_LEN,
    PAYLOAD,
    CHECKSUM
};

struct SerialPayload
{
    uint8_t data[COMM_MAX_PAYLOAD];
    size_t length;
};

class SerialComm
{
public:
    SerialComm()
    {
        p_ser = nullptr;
    }

    void set_serial(HardwareSerial *ser)
    {
        p_ser = ser;
    }

    void wait_handshake()
    {
        empty_input_buffer();

        while (true)
        {
            if (p_ser->available() <= 0)
                continue;

            uint8_t data = (uint8_t)p_ser->read();

            if (data == COMM_HANDSHAKE)
                break;
        }

        p_ser->write(COMM_OK);
        empty_input_buffer();
    }

    void send_handshake()
    {
        empty_output_buffer();

        while (true)
        {
            p_ser->write(COMM_HANDSHAKE);
            delay(500);

            if (p_ser->available() <= 0)
                continue;

            uint8_t response = (uint8_t)p_ser->read();

            if (response == COMM_OK)
                break;
        }
    }

    bool get_payload(SerialPayload &p)
    {
        read_serial();

        if (!p_packet_ready)
            return false;

        memcpy(p.data, p_payload.data, p_payload.length * sizeof(uint8_t));
        p.length = p_payload.length;

        reset_rx();
        return true;
    }

private:
    HardwareSerial *p_ser;

    bool p_packet_ready;
    RxState p_rx_state;
    unsigned long p_last_comm;

    SerialPayload p_payload;
    size_t p_payload_idx;
    int p_payload_sum;


    void empty_input_buffer()
    {
        while (p_ser->available())
            p_ser->read();
    }

    void empty_output_buffer()
    {
        p_ser->flush();
    }

    void reset_rx()
    {
        p_rx_state = FIND_H1;
        p_last_comm = millis();

        p_payload_idx = 0;
        p_payload_sum = 0;
        p_packet_ready = false;
    }

    void read_serial()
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
                    p_rx_state = DAT_LEN;

                else if (b == COMM_HEADER_1)
                    p_rx_state = FIND_H2;

                else
                    p_rx_state = FIND_H1;

                break;
            }

            case DAT_LEN:
            {
                if (b == 0 || b > COMM_MAX_PAYLOAD)
                    p_rx_state = FIND_H1;

                else
                {
                    p_payload.length = b;
                    p_payload_sum = b;
                    p_rx_state = PAYLOAD;
                }

                break;
            }

            case PAYLOAD:
            {
                p_payload.data[p_payload_idx++] = b;
                p_payload_sum += b;

                if (p_payload_idx >= p_payload.length)
                    p_rx_state = CHECKSUM;

                break;
            }

            case CHECKSUM:
            {
                uint8_t checksum_rx = b;
                uint8_t checksum_pl = (uint8_t)((~p_payload_sum) & 0xFF);

                if (checksum_rx == checksum_pl)
                    p_packet_ready = true;

                p_rx_state = FIND_H1;
                break;
            }

            default:
                break;
            }
        }
    }
};

SerialComm comm;

void setup()
{
    // put your setup code here, to run once:
    Serial.begin(115200);
    comm.set_serial(&Serial);

    comm.send_handshake();

    pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
    // put your main code here, to run repeatedly:
    digitalWrite(LED_BUILTIN, HIGH);
    delay(1000);
    digitalWrite(LED_BUILTIN, LOW);
    delay(1000);
}