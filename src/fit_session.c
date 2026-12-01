#include "intern/fit_session.h"
#include "intern/fit_intern.h"

fit_error_t fit_interpret_session_field(fit_session_t* session, const fit_field_definition_t* field, const fit_value_t* value) {
    if (!session || !field || !value)
        return FIT_ERR_INVALID_ARGUMENT;
    
    // ignore invalid values
    if (!value->is_valid)
        return FIT_OK;

    switch (field->field_number) {
        case FIT_SESSION_FIELD_TIMESTAMP: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            session->timestamp = (uint32_t)value->value.unsigned_value;
            session->valid_fields |= FIT_SESSION_TIMESTAMP;
        } break;

        case FIT_SESSION_FIELD_START_TIME: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            session->start_time = (uint32_t)value->value.unsigned_value;
            session->valid_fields |= FIT_SESSION_START_TIME;
        } break;

        case FIT_SESSION_FIELD_SPORT: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            session->sport = (uint8_t)value->value.unsigned_value;
            session->valid_fields |= FIT_SESSION_SPORT;
        } break;

        case FIT_SESSION_FIELD_SUB_SPORT: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            session->sub_sport = (uint8_t)value->value.unsigned_value;
            session->valid_fields |= FIT_SESSION_SUB_SPORT;
        } break;

        case FIT_SESSION_FIELD_TOTAL_ELAPSED_TIME: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            session->total_elapsed_time = value->value.unsigned_value / 1000.0;
            session->valid_fields |= FIT_SESSION_TOTAL_ELAPSED_TIME;
        } break;

        case FIT_SESSION_FIELD_TOTAL_TIMER_TIME: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            session->total_timer_time = value->value.unsigned_value / 1000.0;
            session->valid_fields |= FIT_SESSION_TOTAL_TIMER_TIME;
        } break;

        case FIT_SESSION_FIELD_TOTAL_DISTANCE: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            session->total_distance = value->value.unsigned_value / 100.0;
            session->valid_fields |= FIT_SESSION_TOTAL_DISTANCE;
        } break;

        case FIT_SESSION_FIELD_TOTAL_CALORIES: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            session->total_calories = (uint16_t)value->value.unsigned_value;
            session->valid_fields |= FIT_SESSION_TOTAL_CALORIES;
        } break;

        case FIT_SESSION_FIELD_AVG_HEART_RATE: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            session->avg_heart_rate = (uint8_t)value->value.unsigned_value;
            session->valid_fields |= FIT_SESSION_AVG_HEART_RATE;
        } break;
    }

    return FIT_OK;
}
