#ifndef INCLUDE_INTERN_FIT_RECORD_H_
#define INCLUDE_INTERN_FIT_RECORD_H_

#include "fit/fit_defs.h"
#include <stdint.h>

typedef struct fit_field_definition fit_field_definition_t;
typedef struct fit_value fit_value_t;

#define FIT_FIELD_TIMESTAMP         253
#define FIT_FIELD_POSITION_LAT      0
#define FIT_FIELD_POSITION_LONG     1
#define FIT_FIELD_ALTITUDE          2
#define FIT_FIELD_HEART_RATE        3
#define FIT_FIELD_CADENCE           4
#define FIT_FIELD_DISTANCE          5
#define FIT_FIELD_SPEED             6
#define FIT_FIELD_POWER             7
#define FIT_FIELD_GRADE             9
#define FIT_FIELD_TEMPERATURE       13
#define FIT_FIELD_ACCUMULATED_POWER 29
#define FIT_FIELD_GPS_ACCURACY      31
#define FIT_FIELD_VERTICAL_SPEED    32
#define FIT_FIELD_CALORIES          33
#define FIT_FIELD_ENHANCED_SPEED    73
#define FIT_FIELD_ENHANCED_ALTITUDE 78

typedef enum {
    FIT_RECORD_LATITUDE     = 1 << 0,
    FIT_RECORD_LONGITUDE    = 1 << 1,
    FIT_RECORD_ALTITUDE     = 1 << 2,
    FIT_RECORD_DISTANCE     = 1 << 3,
    FIT_RECORD_SPEED        = 1 << 4,
    FIT_RECORD_HEART_RATE   = 1 << 5,
    FIT_RECORD_CADENCE      = 1 << 6,
    FIT_RECORD_POWER        = 1 << 7,
    FIT_RECORD_GRADE        = 1 << 8,
    FIT_RECORD_TIMESTAMP    = 1 << 9,
    FIT_RECORD_TEMPERATURE  = 1 << 10
} fit_record_field_t;

typedef struct fit_record {
    uint32_t timestamp;
    uint32_t valid_fields;

    double latitude;
    double longitude;
    double altitude;
    double distance;
    double speed;
    double grade;
    int8_t temperature;

    uint8_t heart_rate;
    uint8_t cadence;
    uint16_t power;
} fit_record_t;

fit_error_t fit_interpret_record_field(fit_record_t* record, const fit_field_definition_t* field, const fit_value_t* value);

#endif
