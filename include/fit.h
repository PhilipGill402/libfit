#ifndef INCLUDE_FIT_H_
#define INCLUDE_FIT_H_

#include "fit_defs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct fit_file fit_file_t;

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

fit_file_t* fit_open(const char* pathname);
fit_error_t fit_parse(fit_file_t* file);
size_t fit_record_count(const fit_file_t* file);
const fit_record_t* fit_get_record(const fit_file_t* file, size_t idx);
void fit_close(fit_file_t* file);

#endif
