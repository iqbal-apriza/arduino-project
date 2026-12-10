#ifndef CONFIG_H
#define CONFIG_H

/* =================================== *
 *          STEPPER CONFIG             *
 * =================================== */
// --- I/O ---
#define EN_PIN                  23

#define S1_STEP_PIN             13
#define S1_DIR_PIN              12

#define S2_STEP_PIN             14
#define S2_DIR_PIN              27

#define S3_STEP_PIN             26
#define S3_DIR_PIN              25

#define S4_STEP_PIN             33
#define S4_DIR_PIN              32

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


/* =================================== *
 *            PCA9548A MUX             *
 * =================================== */
#define PCA9548A_ADDR           0x70


/* =================================== *
 *              HC-SR04                *
 * =================================== */
// --- I/O ---
#define HC_TRIG_PIN             3
#define HC_ECHO_PIN             2

// --- Hardware Config ---
#define HC_TIMEOUT              50


/* =================================== *
 *               MPU6050               *
 * =================================== */
#define MPU_CALIB_SAMPLES       2000
#define MPU_CUTOFF_GYRO         0.05


#endif