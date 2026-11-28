#ifndef INCLUDE_FIT_FILE_ID_H_
#define INCLUDE_FIT_FILE_ID_H_

#include <stdint.h>
#include "fit_defs.h"

typedef struct fit_field_definition fit_field_definition_t;
typedef struct fit_value fit_value_t;

#define FIT_FILE_ID_FIELD_TYPE          0
#define FIT_FILE_ID_FIELD_MANUFACTURER  1
#define FIT_FILE_ID_FIELD_PRODUCT       2
#define FIT_FILE_ID_FIELD_SERIAL_NUMBER 3
#define FIT_FILE_ID_FIELD_TIME_CREATED  4
#define FIT_FILE_ID_FIELD_NUMBER        5
#define FIT_FILE_ID_FIELD_PRODUCT_NAME  6

typedef enum {
    FIT_FILE_ID_TYPE            = 1 << 0,
    FIT_FILE_ID_MANUFACTURER    = 1 << 1,
    FIT_FILE_ID_PRODUCT         = 1 << 2,
    FIT_FILE_ID_SERIAL_NUMBER   = 1 << 3,
    FIT_FILE_ID_TIME_CREATED    = 1 << 4,
    FIT_FILE_ID_NUMBER          = 1 << 5,
    FIT_FILE_ID_PRODUCT_NAME    = 1 << 6,
} fit_file_id_type_t;

typedef struct fit_file_id {
    uint32_t valid_fields;

    uint8_t type;
    uint16_t manufacturer;
    uint16_t product;
    uint32_t serial_number; // TODO: add support once uint32z is supported
    uint32_t time_created;
    uint16_t number;
    char* product_name;
} fit_file_id_t;

fit_error_t fit_interpret_file_id_field(fit_file_id_t* file_id, const fit_field_definition_t* field, const fit_value_t* value);

#endif
