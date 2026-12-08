#ifndef CONFIG_H
#define CONFIG_H

/* =================================== *
 *          STEPPER CONFIG             *
 * =================================== */
// --- I/O ---
#define EN_PIN                  13

#define S1_STEP_PIN             2
#define S1_DIR_PIN              3

#define S2_STEP_PIN             4
#define S2_DIR_PIN              5

#define S3_STEP_PIN             0
#define S3_DIR_PIN              0

#define S4_STEP_PIN             0
#define S4_DIR_PIN              0

// --- Hardware Config ---
#define STEPPER_FULL_STEP       200
#define MICROSTEPPING           16


/* =================================== *
 *           MOTOR CONFIG              *
 * =================================== */
// --- I/O ---
#define M1_PWM                  6
#define M1_INA                  13
#define M1_INB                  12

#define M2_PWM                  5
#define M2_INA                  11
#define M2_INB                  10

#define M3_PWM                  0
#define M3_INA                  0
#define M3_INB                  0

#define M4_PWM                  0
#define M4_INA                  0
#define M4_INB                  0


/* =================================== *
 *           COMMUNICATION             *
 * =================================== */
#define COMM_HEADER_1           0xAA
#define COMM_HEADER_2           0xBB
#define COMM_HANDSHAKE          0xCC

#define COMM_TIMEOUT            500
#define COMM_PAYLOAD_SIZE       5

#endif