#ifndef INCLUDE_INTERN_FIT_EVENT_H_
#define INCLUDE_INTERN_FIT_EVENT_H_

#include <stdint.h>
#include "fit/fit_defs.h"

typedef struct fit_field_definition fit_field_definition_t;
typedef struct fit_value fit_value_t;

#define FIT_EVENT_FIELD_TIMESTAMP    253
#define FIT_EVENT_FIELD_EVENT          0
#define FIT_EVENT_FIELD_EVENT_TYPE     1
#define FIT_EVENT_FIELD_DATA16         2
#define FIT_EVENT_FIELD_DATA           3
#define FIT_EVENT_FIELD_EVENT_GROUP    4

typedef enum {
    FIT_EVENT_TIMESTAMP   = 1u << 0,
    FIT_EVENT_EVENT       = 1u << 1,
    FIT_EVENT_EVENT_TYPE  = 1u << 2,
    FIT_EVENT_DATA16      = 1u << 3,
    FIT_EVENT_DATA        = 1u << 4,
    FIT_EVENT_EVENT_GROUP = 1u << 5
} fit_event_field_t;

typedef struct {
    uint32_t valid_fields;

    uint32_t timestamp;

    uint8_t event;
    uint8_t event_type;

    uint16_t data16;
    uint32_t data;
    uint8_t event_group;
} fit_event_t;

fit_error_t fit_interpret_event_field(fit_event_t* event, const fit_field_definition_t* field, const fit_value_t* value);

#endif
