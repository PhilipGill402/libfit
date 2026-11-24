#ifndef INCLUDE_FIT_INTERN_H_
#define INCLUDE_FIT_INTERN_H_

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "fit.h"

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
} fit_record_type_t;

typedef struct fit_record_header {
    fit_record_type_t type;
    uint8_t data;
    uint8_t local_number;
} fit_record_header_t;

typedef struct fit_field_definition {

} fit_field_definition_t;

typedef struct fit_definition {

} fit_definition_t;

#endif
