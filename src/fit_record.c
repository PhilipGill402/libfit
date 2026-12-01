#include "intern/fit_record.h"
#include "intern/fit_intern.h"

fit_error_t fit_interpret_record_field(fit_record_t* record, const fit_field_definition_t* field, const fit_value_t* value) {
    if (!record || !field || !value)
        return FIT_ERR_INVALID_ARGUMENT;
    
    // ignore invalid values
    if (!value->is_valid)
        return FIT_OK;

    switch(field->field_number) {
        case FIT_FIELD_TIMESTAMP: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            record->timestamp = (uint32_t)value->value.unsigned_value;
            record->valid_fields |= FIT_RECORD_TIMESTAMP;
        } break;

        case FIT_FIELD_POSITION_LAT: {
            if (value->base_type != FIT_BASE_TYPE_S32BIT)
                return FIT_ERR_FORMAT;

            record->latitude = (value->value.signed_value * 180.0) / 2147483648.0;
            record->valid_fields |= FIT_RECORD_LATITUDE;
        } break;

        case FIT_FIELD_POSITION_LONG: {
            if (value->base_type != FIT_BASE_TYPE_S32BIT)
                return FIT_ERR_FORMAT;

            record->longitude = (value->value.signed_value * 180.0) / 2147483648.0;
            record->valid_fields |= FIT_RECORD_LONGITUDE;
        } break;

        case FIT_FIELD_ALTITUDE: {
            // if enhanced altitude has already been parsed, don't overwrite it
            if (record->valid_fields & FIT_RECORD_ALTITUDE)
                break;

            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            record->altitude = (value->value.unsigned_value / 5.0) - 500;
            record->valid_fields |= FIT_RECORD_ALTITUDE;
        } break;
        
        case FIT_FIELD_HEART_RATE: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            record->heart_rate = (uint8_t)value->value.unsigned_value;
            record->valid_fields |= FIT_RECORD_HEART_RATE;
        } break;

        case FIT_FIELD_CADENCE: {
            if (value->base_type != FIT_BASE_TYPE_U8BIT)
                return FIT_ERR_FORMAT;

            record->cadence = (uint8_t)value->value.unsigned_value;
            record->valid_fields |= FIT_RECORD_CADENCE;
        } break;

        case FIT_FIELD_DISTANCE: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            record->distance = value->value.unsigned_value / 100.0;
            record->valid_fields |= FIT_RECORD_DISTANCE;
        } break;

        case FIT_FIELD_SPEED: {
            // if enhanced speed has already been parsed, don't overwrite it
            if (record->valid_fields & FIT_RECORD_SPEED)
                break;

            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            record->speed = value->value.unsigned_value / 1000.0;
            record->valid_fields |= FIT_RECORD_SPEED;
        } break;

        case FIT_FIELD_POWER: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            record->power = value->value.unsigned_value;
            record->valid_fields |= FIT_RECORD_POWER;
        } break;

        case FIT_FIELD_GRADE: {
            if (value->base_type != FIT_BASE_TYPE_S16BIT)
                return FIT_ERR_FORMAT;

            record->grade = value->value.signed_value / 100.0;
            record->valid_fields |= FIT_RECORD_GRADE;
        } break;

        case FIT_FIELD_TEMPERATURE: {
            if (value->base_type != FIT_BASE_TYPE_S8BIT)
                return FIT_ERR_FORMAT;

            record->temperature = (int8_t)value->value.signed_value;
            record->valid_fields |= FIT_RECORD_TEMPERATURE;
        } break;

        case FIT_FIELD_ACCUMULATED_POWER: break;
        case FIT_FIELD_GPS_ACCURACY: break;
        case FIT_FIELD_VERTICAL_SPEED: break;
        case FIT_FIELD_CALORIES: break;

        case FIT_FIELD_ENHANCED_SPEED: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            record->speed = value->value.unsigned_value / 1000.0;
            record->valid_fields |= FIT_RECORD_SPEED;
        } break;

        case FIT_FIELD_ENHANCED_ALTITUDE: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            record->altitude = (value->value.unsigned_value / 5.0) - 500;
            record->valid_fields |= FIT_RECORD_ALTITUDE;
        } break;
    }

    return FIT_OK;
}
