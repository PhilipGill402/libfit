#include "intern/fit_lap.h"
#include "intern/fit_intern.h"

fit_error_t fit_interpret_lap_field(fit_lap_t* lap, const fit_field_definition_t* field, const fit_value_t* value) {
    if (!lap || !field || !value)
        return FIT_ERR_INVALID_ARGUMENT;

    if (!value->is_valid)
        return FIT_OK;

    switch(field->field_number) {
        case FIT_LAP_FIELD_MESSAGE_INDEX: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->message_index = (uint16_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_MESSAGE_INDEX;
        } break;

        case FIT_LAP_FIELD_TIMESTAMP: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            lap->timestamp = (uint32_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_TIMESTAMP;
        } break;

        case FIT_LAP_FIELD_START_TIME: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            lap->start_time = (uint32_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_START_TIME;
        } break;

        case FIT_LAP_FIELD_TOTAL_ELAPSED_TIME: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            lap->total_elapsed_time = value->value.unsigned_value / 1000.0;
            lap->valid_fields |= FIT_LAP_TOTAL_ELAPSED_TIME;
        } break;

        case FIT_LAP_FIELD_TOTAL_TIMER_TIME: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            lap->total_timer_time = value->value.unsigned_value / 1000.0;
            lap->valid_fields |= FIT_LAP_TOTAL_TIMER_TIME;
        } break;

        case FIT_LAP_FIELD_TOTAL_DISTANCE: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            lap->total_distance = value->value.unsigned_value / 100.0;
            lap->valid_fields |= FIT_LAP_TOTAL_DISTANCE;
        } break;

        case FIT_LAP_FIELD_TOTAL_CALORIES: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->total_calories = (uint16_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_TOTAL_CALORIES;
        } break;

        case FIT_LAP_FIELD_AVG_SPEED: {
            if (lap->valid_fields & FIT_LAP_AVG_SPEED)
                break;

            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->avg_speed = value->value.unsigned_value / 1000.0;
            lap->valid_fields |= FIT_LAP_AVG_SPEED;
        } break;

        case FIT_LAP_FIELD_MAX_SPEED: {
            if (lap->valid_fields & FIT_LAP_MAX_SPEED)
                break;

            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->max_speed = value->value.unsigned_value / 1000.0;
            lap->valid_fields |= FIT_LAP_MAX_SPEED;
        } break;

        case FIT_LAP_FIELD_ENHANCED_AVG_SPEED: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            lap->avg_speed = value->value.unsigned_value / 1000.0;
            lap->valid_fields |= FIT_LAP_AVG_SPEED;
        } break;

        case FIT_LAP_FIELD_ENHANCED_MAX_SPEED: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            lap->max_speed = value->value.unsigned_value / 1000.0;
            lap->valid_fields |= FIT_LAP_MAX_SPEED;
        } break;

        case FIT_LAP_FIELD_AVG_HEART_RATE: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            lap->avg_heart_rate = (uint8_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_AVG_HEART_RATE;
        } break;

        case FIT_LAP_FIELD_MAX_HEART_RATE: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            lap->max_heart_rate = (uint8_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_MAX_HEART_RATE;
        } break;

        case FIT_LAP_FIELD_AVG_CADENCE: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            lap->avg_cadence = (uint8_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_AVG_CADENCE;
        } break;

        case FIT_LAP_FIELD_MAX_CADENCE: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            lap->max_cadence = (uint8_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_MAX_CADENCE;
        } break;

        case FIT_LAP_FIELD_AVG_POWER: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->avg_power = (uint16_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_AVG_POWER;
        } break;

        case FIT_LAP_FIELD_MAX_POWER: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->max_power = (uint16_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_MAX_POWER;
        } break;

        case FIT_LAP_FIELD_NORMALIZED_POWER: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->normalized_power = (uint16_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_NORMALIZED_POWER;
        } break;

        case FIT_LAP_FIELD_TOTAL_ASCENT: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->total_ascent = (uint16_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_TOTAL_ASCENT;
        } break;

        case FIT_LAP_FIELD_TOTAL_DESCENT: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            lap->total_descent = (uint16_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_TOTAL_DESCENT;
        } break;

        case FIT_LAP_FIELD_INTENSITY: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            lap->intensity = (uint8_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_INTENSITY;
        } break;

        case FIT_LAP_FIELD_LAP_TRIGGER: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            lap->lap_trigger = (uint8_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_LAP_TRIGGER;
        } break;

        case FIT_LAP_FIELD_SPORT: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            lap->sport = (uint8_t)value->value.unsigned_value;
            lap->valid_fields |= FIT_LAP_SPORT;
        } break;
    }

    return FIT_OK;
}
