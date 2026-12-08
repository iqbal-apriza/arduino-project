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
#define PWM_1                   11
#define IN_1A                   9
#define IN_1B                   8

#define PWM_2                   10
#define IN_2A                   7
#define IN_2B                   6

#define PWM_3                   11
#define IN_3A                   9
#define IN_3B                   8

#define PWM_4                   10
#define IN_4A                   7
#define IN_4B                   6


/* =================================== *
 *           COMMUNICATION             *
 * =================================== */
#define COMM_HEADER_1           0xAA
#define COMM_HEADER_2           0xBB
#define COMM_HANDSHAKE          0xCC

#define COMM_TIMEOUT            500
#define COMM_PAYLOAD_SIZE       5

#endif