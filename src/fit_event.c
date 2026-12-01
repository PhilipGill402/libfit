#include "intern/fit_event.h"
#include "intern/fit_intern.h"

fit_error_t fit_interpret_event_field(fit_event_t* event, const fit_field_definition_t* field, const fit_value_t* value) {
    if (!event || !field || !value)
        return FIT_ERR_INVALID_ARGUMENT;

    if (!value->is_valid)
        return FIT_OK;

    switch (field->field_number) {
        case FIT_EVENT_FIELD_TIMESTAMP: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            event->timestamp = (uint32_t)value->value.unsigned_value;
            event->valid_fields |= FIT_EVENT_TIMESTAMP;
        } break;

        case FIT_EVENT_FIELD_EVENT: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            event->event = (uint8_t)value->value.unsigned_value;
            event->valid_fields |= FIT_EVENT_EVENT;
        } break;

        case FIT_EVENT_FIELD_EVENT_TYPE: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            event->event_type = (uint8_t)value->value.unsigned_value;
            event->valid_fields |= FIT_EVENT_EVENT_TYPE;
        } break;

        case FIT_EVENT_FIELD_DATA16: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            event->data16 = (uint16_t)value->value.unsigned_value;
            event->valid_fields |= FIT_EVENT_DATA16;
        } break;

        case FIT_EVENT_FIELD_DATA: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            event->data = (uint32_t)value->value.unsigned_value;
            event->valid_fields |= FIT_EVENT_DATA;
        } break;

        case FIT_EVENT_FIELD_EVENT_GROUP: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            event->event_group = (uint8_t)value->value.unsigned_value;
            event->valid_fields |= FIT_EVENT_EVENT_GROUP;
        } break;
    }

    return FIT_OK;
}
