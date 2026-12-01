#include "intern/fit_file_id.h"
#include "intern/fit_intern.h"
#include <string.h>
#include <stdlib.h>

fit_error_t fit_interpret_file_id_field(fit_file_id_t* file_id, const fit_field_definition_t* field, const fit_value_t* value) {
    if (!file_id || !field || !value)
        return FIT_ERR_INVALID_ARGUMENT;

    // ignore invalid values
    if (!value->is_valid)
        return FIT_OK;

    switch (field->field_number) {
        case FIT_FILE_ID_FIELD_TYPE: {
            if (value->base_type != FIT_BASE_TYPE_ENUM)
                return FIT_ERR_FORMAT;

            file_id->type = (uint8_t)value->value.unsigned_value;
            file_id->valid_fields |= FIT_FILE_ID_TYPE;
        } break;

        case FIT_FILE_ID_FIELD_MANUFACTURER: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            file_id->manufacturer = (uint16_t)value->value.unsigned_value;
            file_id->valid_fields |= FIT_FILE_ID_MANUFACTURER;
        } break;

        case FIT_FILE_ID_FIELD_PRODUCT: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            file_id->product = (uint16_t)value->value.unsigned_value;
            file_id->valid_fields |= FIT_FILE_ID_PRODUCT;
        } break;

        case FIT_FILE_ID_FIELD_SERIAL_NUMBER: {
            if (value->base_type != FIT_BASE_TYPE_U32ZBIT)
                return FIT_ERR_FORMAT;
            
            file_id->serial_number = (uint32_t)value->value.unsigned_value;
            file_id->valid_fields |= FIT_FILE_ID_SERIAL_NUMBER;
        } break;

        case FIT_FILE_ID_FIELD_TIME_CREATED: {
            if (value->base_type != FIT_BASE_TYPE_U32BIT)
                return FIT_ERR_FORMAT;

            file_id->time_created = (uint32_t)value->value.unsigned_value;
            file_id->valid_fields |= FIT_FILE_ID_TIME_CREATED;
        } break;

        case FIT_FILE_ID_FIELD_NUMBER: {
            if (value->base_type != FIT_BASE_TYPE_U16BIT)
                return FIT_ERR_FORMAT;

            file_id->number = (uint16_t)value->value.unsigned_value;
            file_id->valid_fields |= FIT_FILE_ID_NUMBER;
        } break;

        case FIT_FILE_ID_FIELD_PRODUCT_NAME: {
            if (value->base_type != FIT_BASE_TYPE_STRING)
                return FIT_ERR_FORMAT;
             
            size_t len = strlen(value->value.str);
            file_id->product_name = malloc(len + 1);
            if (!file_id->product_name)
                return FIT_ERR_MEMORY;
            strcpy(file_id->product_name, value->value.str);

            file_id->valid_fields |= FIT_FILE_ID_PRODUCT_NAME;
        } break;
    }

    return FIT_OK;
}
