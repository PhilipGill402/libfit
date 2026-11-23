#ifndef INCLUDE_FIT_H_
#define INCLUDE_FIT_H_

#include "fit_defs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct fit_file fit_file_t;

typedef enum {
    FIT_FIELD_HEART_RATE = 1 << 0,
    FIT_FIELD_POWER      = 1 << 1,
    FIT_FIELD_SPEED      = 1 << 2,
    FIT_FIELD_DISTANCE   = 1 << 3
} fit_field_flag_t;

typedef struct fit_record {
    uint32_t timestamp;
    fit_field_flag_t fields;
    uint8_t heart_rate;
    uint16_t power;
    double speed;
    double distance;
} fit_record_t;

fit_file_t* fit_open(const char* pathname);
fit_error_t fit_parse(fit_file_t* file);
size_t fit_record_count(const fit_file_t* file);
const fit_record_t* fit_get_record(const fit_file_t* file, size_t idx);
void fit_close(fit_file_t* file);

#endif
