#ifndef INCLUDE_FIT_INTERN_H_
#define INCLUDE_FIT_INTERN_H_

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "fit.h"

#define FIT_DATA_TIMESTAMP      253
#define FIT_DATA_HEART_RATE     3
#define FIT_DATA_CADENCE        4
#define FIT_DATA_DISTANCE       5
#define FIT_DATA_SPEED          6
#define FIT_DATA_ALTITUDE       2
#define FIT_DATA_POWER          7

#define FIT_BASE_TYPE_ENUM      0x00
#define FIT_BASE_TYPE_S8BIT     0x01
#define FIT_BASE_TYPE_U8BIT     0x02
#define FIT_BASE_TYPE_S16BIT    0x83
#define FIT_BASE_TYPE_U16BIT    0x84
#define FIT_BASE_TYPE_S32BIT    0x85
#define FIT_BASE_TYPE_U32BIT    0x86
#define FIT_BASE_TYPE_STRING    0x07
#define FIT_BASE_TYPE_F32BIT    0x88

#define FIT_GLOBAL_FILE_ID      0
#define FIT_GLOBAL_SESSION      18
#define FIT_GLOBAL_LAP          19
#define FIT_GLOBAL_RECORD       20
#define FIT_GLOBAL_EVENT        21
#define FIT_GLOBAL_ACTIVITY     34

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

struct fit_file {
    FILE* stream;
    fit_record_t* records;
    size_t record_count;
    size_t record_capacity;
};

typedef enum {
    FIT_DEFINITION,
    FIT_DATA,
    FIT_TIMESTAMP,
    FIT_INVALID
} fit_record_header_type_t;

typedef struct fit_record_header {
    fit_record_header_type_t type;
    uint8_t data;
    uint8_t local_number;
} fit_record_header_t;

typedef struct fit_field_definition {
    uint8_t field_number;
    uint8_t size;
    uint8_t base_type;
} fit_field_definition_t;

typedef struct fit_dev_definition {
    uint8_t dev_number;
    uint8_t size;
    uint8_t dev_idx;
} fit_dev_definition_t;

typedef struct fit_definition {
    uint8_t is_valid;
    uint8_t architecture;
    uint16_t global_number;
    uint8_t num_fields;
    fit_field_definition_t* field_definitions;
    uint8_t num_dev_fields;
    fit_dev_definition_t* developer_definitions;
} fit_definition_t;

typedef struct fit_value {
    uint8_t is_valid;
    uint8_t base_type;

    union {
        uint64_t unsigned_value;
        int64_t signed_value;
        double float_value;
        char* str;
    } value; 
} fit_value_t;

#endif
