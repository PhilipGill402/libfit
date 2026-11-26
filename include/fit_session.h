#ifndef INCLUDE_FIT_SESSION_H_
#define INCLUDE_FIT_SESSION_H_

#include "fit_defs.h"
#include <stdint.h>

typedef struct fit_value fit_value_t;
typedef struct fit_field_definition fit_field_definition_t;

#define FIT_SESSION_FIELD_TIMESTAMP                   253
#define FIT_SESSION_FIELD_START_TIME                  2
#define FIT_SESSION_FIELD_SPORT                       5
#define FIT_SESSION_FIELD_SUB_SPORT                   6
#define FIT_SESSION_FIELD_TOTAL_ELAPSED_TIME          7
#define FIT_SESSION_FIELD_TOTAL_TIMER_TIME            8
#define FIT_SESSION_FIELD_TOTAL_DISTANCE              9
#define FIT_SESSION_FIELD_TOTAL_CALORIES              11
#define FIT_SESSION_FIELD_AVG_SPEED                   14
#define FIT_SESSION_FIELD_MAX_SPEED                   15
#define FIT_SESSION_FIELD_ENHANCED_AVG_SPEED          124
#define FIT_SESSION_FIELD_ENHANCED_MAX_SPEED          125
#define FIT_SESSION_FIELD_AVG_HEART_RATE              16
#define FIT_SESSION_FIELD_MAX_HEART_RATE              17
#define FIT_SESSION_FIELD_AVG_CADENCE                 18
#define FIT_SESSION_FIELD_MAX_CADENCE                 19
#define FIT_SESSION_FIELD_AVG_POWER                   20
#define FIT_SESSION_FIELD_MAX_POWER                   21
#define FIT_SESSION_FIELD_TOTAL_ASCENT                22
#define FIT_SESSION_FIELD_TOTAL_DESCENT               23
#define FIT_SESSION_FIELD_TOTAL_TRAINING_EFFECT       24
#define FIT_SESSION_FIELD_NORMALIZED_POWER            34
#define FIT_SESSION_FIELD_TRAINING_STRESS_SCORE       35
#define FIT_SESSION_FIELD_INTENSITY_FACTOR            36
#define FIT_SESSION_FIELD_FIRST_LAP_INDEX             25
#define FIT_SESSION_FIELD_NUM_LAPS                    26
#define FIT_SESSION_FIELD_POOL_LENGTH                 44
#define FIT_SESSION_FIELD_NUM_ACTIVE_LENGTHS          47
#define FIT_SESSION_FIELD_TOTAL_MOVING_TIME           59
#define FIT_SESSION_FIELD_AVG_VERTICAL_OSCILLATION    89
#define FIT_SESSION_FIELD_AVG_STANCE_TIME_PERCENT     90
#define FIT_SESSION_FIELD_AVG_STANCE_TIME             91
#define FIT_SESSION_FIELD_AVG_STEP_LENGTH             134


typedef enum {
    FIT_SESSION_TIMESTAMP                   = 1ULL << 0,
    FIT_SESSION_START_TIME                  = 1ULL << 1,
    FIT_SESSION_SPORT                       = 1ULL << 2,
    FIT_SESSION_SUB_SPORT                   = 1ULL << 3,
    FIT_SESSION_TOTAL_ELAPSED_TIME          = 1ULL << 4,
    FIT_SESSION_TOTAL_TIMER_TIME            = 1ULL << 5,
    FIT_SESSION_TOTAL_DISTANCE              = 1ULL << 6,
    FIT_SESSION_TOTAL_CALORIES              = 1ULL << 7,
    FIT_SESSION_AVG_SPEED                   = 1ULL << 8,
    FIT_SESSION_MAX_SPEED                   = 1ULL << 9,
    FIT_SESSION_ENHANCED_AVG_SPEED          = 1ULL << 10,
    FIT_SESSION_ENHANCED_MAX_SPEED          = 1ULL << 11,
    FIT_SESSION_AVG_HEART_RATE              = 1ULL << 12,
    FIT_SESSION_MAX_HEART_RATE              = 1ULL << 13,
    FIT_SESSION_AVG_CADENCE                 = 1ULL << 14,
    FIT_SESSION_MAX_CADENCE                 = 1ULL << 15,
    FIT_SESSION_AVG_POWER                   = 1ULL << 16,
    FIT_SESSION_MAX_POWER                   = 1ULL << 17,
    FIT_SESSION_TOTAL_ASCENT                = 1ULL << 18,
    FIT_SESSION_TOTAL_DESCENT               = 1ULL << 19,
    FIT_SESSION_TOTAL_TRAINING_EFFECT       = 1ULL << 20,
    FIT_SESSION_NORMALIZED_POWER            = 1ULL << 21,
    FIT_SESSION_TRAINING_STRESS_SCORE       = 1ULL << 22,
    FIT_SESSION_INTENSITY_FACTOR            = 1ULL << 23,
    FIT_SESSION_FIRST_LAP_INDEX             = 1ULL << 24,
    FIT_SESSION_NUM_LAPS                    = 1ULL << 25,
    FIT_SESSION_POOL_LENGTH                 = 1ULL << 26,
    FIT_SESSION_NUM_ACTIVE_LENGTHS          = 1ULL << 27,
    FIT_SESSION_TOTAL_MOVING_TIME           = 1ULL << 28,
    FIT_SESSION_AVG_VERTICAL_OSCILLATION    = 1ULL << 29,
    FIT_SESSION_AVG_STANCE_TIME_PERCENT     = 1ULL << 30,
    FIT_SESSION_AVG_STANCE_TIME             = 1ULL << 31,
    FIT_SESSION_AVG_STEP_LENGTH             = 1ULL << 32
} fit_session_field_t;

typedef struct {
    uint32_t timestamp;
    uint32_t start_time;
    uint64_t valid_fields;

    uint8_t sport;
    uint8_t sub_sport;

    double total_elapsed_time;
    double total_timer_time;
    double total_distance;

    double avg_speed;
    double max_speed;

    uint16_t total_calories;

    uint8_t avg_heart_rate;
    uint8_t max_heart_rate;
    uint8_t avg_cadence;
    uint8_t max_cadence;

    uint16_t avg_power;
    uint16_t max_power;

    uint16_t total_ascent;
    uint16_t total_descent;
} fit_session_t;

fit_error_t fit_interpret_session_field(fit_session_t* session, const fit_field_definition_t* field, const fit_value_t* value);

#endif
