#ifndef INCLUDE_INTERN_FIT_LAP_H_
#define INCLUDE_INTERN_FIT_LAP_H_

#include <stdint.h>
#include "fit/fit_defs.h"

typedef struct fit_field_definition fit_field_definition_t;
typedef struct fit_value fit_value_t;

#define FIT_LAP_FIELD_MESSAGE_INDEX       254
#define FIT_LAP_FIELD_TIMESTAMP           253
#define FIT_LAP_FIELD_START_TIME            2
#define FIT_LAP_FIELD_TOTAL_ELAPSED_TIME    7
#define FIT_LAP_FIELD_TOTAL_TIMER_TIME      8
#define FIT_LAP_FIELD_TOTAL_DISTANCE        9
#define FIT_LAP_FIELD_TOTAL_CALORIES       11
#define FIT_LAP_FIELD_AVG_SPEED            13
#define FIT_LAP_FIELD_MAX_SPEED            14
#define FIT_LAP_FIELD_ENHANCED_AVG_SPEED  110
#define FIT_LAP_FIELD_ENHANCED_MAX_SPEED  111
#define FIT_LAP_FIELD_AVG_HEART_RATE       15
#define FIT_LAP_FIELD_MAX_HEART_RATE       16
#define FIT_LAP_FIELD_AVG_CADENCE          17
#define FIT_LAP_FIELD_MAX_CADENCE          18
#define FIT_LAP_FIELD_AVG_POWER            19
#define FIT_LAP_FIELD_MAX_POWER            20
#define FIT_LAP_FIELD_NORMALIZED_POWER     33
#define FIT_LAP_FIELD_TOTAL_ASCENT         21
#define FIT_LAP_FIELD_TOTAL_DESCENT        22
#define FIT_LAP_FIELD_INTENSITY            23
#define FIT_LAP_FIELD_LAP_TRIGGER          24
#define FIT_LAP_FIELD_SPORT                25

typedef enum {
    FIT_LAP_MESSAGE_INDEX      = 1ULL << 0,
    FIT_LAP_TIMESTAMP          = 1ULL << 1,
    FIT_LAP_START_TIME         = 1ULL << 2,
    FIT_LAP_TOTAL_ELAPSED_TIME = 1ULL << 3,
    FIT_LAP_TOTAL_TIMER_TIME   = 1ULL << 4,
    FIT_LAP_TOTAL_DISTANCE     = 1ULL << 5,
    FIT_LAP_TOTAL_CALORIES     = 1ULL << 6,
    FIT_LAP_AVG_SPEED          = 1ULL << 7,
    FIT_LAP_MAX_SPEED          = 1ULL << 8,
    FIT_LAP_ENHANCED_AVG_SPEED = 1ULL << 9,
    FIT_LAP_ENHANCED_MAX_SPEED = 1ULL << 10,
    FIT_LAP_AVG_HEART_RATE     = 1ULL << 11,
    FIT_LAP_MAX_HEART_RATE     = 1ULL << 12,
    FIT_LAP_AVG_CADENCE        = 1ULL << 13,
    FIT_LAP_MAX_CADENCE        = 1ULL << 14,
    FIT_LAP_AVG_POWER          = 1ULL << 15,
    FIT_LAP_MAX_POWER          = 1ULL << 16,
    FIT_LAP_NORMALIZED_POWER   = 1ULL << 17,
    FIT_LAP_TOTAL_ASCENT       = 1ULL << 18,
    FIT_LAP_TOTAL_DESCENT      = 1ULL << 19,
    FIT_LAP_INTENSITY          = 1ULL << 20,
    FIT_LAP_LAP_TRIGGER        = 1ULL << 21,
    FIT_LAP_SPORT              = 1ULL << 22
} fit_lap_field_t;

typedef struct {
    uint64_t valid_fields;

    uint16_t message_index;
    uint32_t timestamp;
    uint32_t start_time;

    double total_elapsed_time;
    double total_timer_time;
    double total_distance;

    uint16_t total_calories;

    double avg_speed;
    double max_speed;

    uint8_t avg_heart_rate;
    uint8_t max_heart_rate;

    uint8_t avg_cadence;
    uint8_t max_cadence;

    uint16_t avg_power;
    uint16_t max_power;
    uint16_t normalized_power;

    uint16_t total_ascent;
    uint16_t total_descent;

    uint8_t intensity;
    uint8_t lap_trigger;
    uint8_t sport;
} fit_lap_t;

fit_error_t fit_interpret_lap_field(fit_lap_t* lap, const fit_field_definition_t* field, const fit_value_t* value);

#endif
