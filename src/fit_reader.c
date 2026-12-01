#include "intern/fit_reader.h"
#include "intern/fit_intern.h"
#include "intern/fit_record.h"
#include "intern/fit_session.h"
#include "intern/fit_file_id.h"
#include "intern/fit_lap.h"
#include "intern/fit_event.h"
#include <stdlib.h>
#include <string.h>

static const uint16_t crc_table[16] = {
    0x0000, 0xCC01, 0xD801, 0x1400,
    0xF001, 0x3C00, 0x2800, 0xE401,
    0xA001, 0x6C00, 0x7800, 0xB401,
    0x5000, 0x9C01, 0x8801, 0x4400
};

static uint8_t fit_laps_realloc(fit_file_t* file) {
    file->laps = realloc(file->laps, sizeof(fit_lap_t) * file->lap_capacity * 2);
    if (!file->laps)
        return 0;

    file->lap_capacity *= 2;
    return 1;
}

static uint8_t fit_records_realloc(fit_file_t* file) {
    file->records = realloc(file->records, sizeof(fit_record_t) * file->record_capacity * 2);
    if (!file->records)
        return 0;

    file->record_capacity *= 2;
    return 1;
}

static uint8_t fit_sessions_realloc(fit_file_t* file) {
    file->sessions = realloc(file->sessions, sizeof(fit_session_t) * file->session_capacity * 2);
    if (!file->sessions)
        return 0;

    file->session_capacity *= 2;
    return 1;
}

static uint8_t fit_events_realloc(fit_file_t* file) {
    file->events = realloc(file->events, sizeof(fit_event_t) * file->event_capacity * 2);
    if (!file->events)
        return 0;

    file->event_capacity *= 2;
    return 1;
}

static uint8_t fit_event_append(fit_file_t* file, fit_event_t* event) {
    while (file->event_count >= file->event_capacity) {
        if (!fit_events_realloc(file))
            return 0;
    }

    file->events[file->event_count++] = *event;
    return 1;
}

static uint8_t fit_lap_append(fit_file_t* file, fit_lap_t* lap) {
    while (file->lap_count >= file->lap_capacity) {
        if (!fit_laps_realloc(file))
            return 0;
    }
    
    file->laps[file->lap_count++] = *lap;

    return 1;
}

static uint8_t fit_record_append(fit_file_t* file, fit_record_t* record) {
    while (file->record_count >= file->record_capacity) {
        if (!fit_records_realloc(file))
            return 0;
    }
    
    file->records[file->record_count++] = *record;

    return 1;
}

static uint8_t fit_session_append(fit_file_t* file, fit_session_t* session) {
    while (file->session_count >= file->session_capacity) {
        if (!fit_sessions_realloc(file))
            return 0;
    }

    file->sessions[file->session_count++] = *session;

    return 1;
}

static uint16_t fit_crc_update(uint16_t crc, uint8_t byte) {
    uint8_t lower = byte & 0xF;
    uint8_t upper = (byte >> 4) & 0xF;

    uint16_t crc_lower_value = crc_table[lower];
    uint8_t shifted_crc = crc & 0xF;
    crc = (crc >> 4) ^ crc_table[shifted_crc] ^ crc_lower_value;

    uint16_t crc_upper_value = crc_table[upper];
    shifted_crc = crc & 0xF;
    crc = (crc >> 4) ^ crc_table[shifted_crc] ^ crc_upper_value;

    return crc;
}

static uint8_t fit_crc_check(const fit_header_t* header, uint16_t crc) {
    if (header->header_size == 12 || header->crc == 0)
        return 1;
    
    return header->crc == crc;
}

static uint8_t fit_read_data(FILE* stream, uint8_t* buffer, size_t num_bytes) {
    size_t bytes_read = fread(buffer, 1, num_bytes, stream);
    if (bytes_read != num_bytes)
        return 0;

    return 1;
}

static fit_error_t fit_decode_uint(const uint8_t* buffer, size_t count, uint8_t architecture, uint64_t* result) {
    if (!buffer || !result)
        return FIT_ERR_FORMAT;

    if (count == 1) {
        *result = buffer[0];
        if (architecture != 0 && architecture != 1)
            return FIT_ERR_FORMAT;

        return FIT_OK;
    } else if (count == 2) {
        uint16_t ret = 0;
        if (architecture == 0)
            ret = ((uint16_t)buffer[1] << 8) |
                   (uint16_t)buffer[0]; 
        else if (architecture == 1)
            ret = ((uint16_t)buffer[0] << 8) |
                   (uint16_t)buffer[1];
        else
            return FIT_ERR_FORMAT;
        
        *result = ret;
        return FIT_OK;
    } else if (count == 4) {
        uint32_t ret = 0;
        if (architecture == 0)
            ret = ((uint32_t)buffer[3] << 24) |
                  ((uint32_t)buffer[2] << 16) |
                  ((uint32_t)buffer[1] << 8) |
                  ((uint32_t)buffer[0]);
        else if (architecture == 1)
            ret = ((uint32_t)buffer[0] << 24) |
                  ((uint32_t)buffer[1] << 16) |
                  ((uint32_t)buffer[2] << 8) |
                  ((uint32_t)buffer[3]);
        else
            return FIT_ERR_FORMAT;

        *result = ret;
        return FIT_OK;
    } else if (count == 8) {
        uint64_t ret = 0;
        if (architecture == 0)
            ret = ((uint64_t)buffer[7] << 56) |
                  ((uint64_t)buffer[6] << 48) |
                  ((uint64_t)buffer[5] << 40) |
                  ((uint64_t)buffer[4] << 32) |
                  ((uint64_t)buffer[3] << 24) |
                  ((uint64_t)buffer[2] << 16) |
                  ((uint64_t)buffer[1] << 8)  |
                  ((uint64_t)buffer[0]);
        else if (architecture == 1)
            ret = ((uint64_t)buffer[0] << 56) |
                  ((uint64_t)buffer[1] << 48) |
                  ((uint64_t)buffer[2] << 40) |
                  ((uint64_t)buffer[3] << 32) |
                  ((uint64_t)buffer[4] << 24) |
                  ((uint64_t)buffer[5] << 16) |
                  ((uint64_t)buffer[6] << 8)  |
                  ((uint64_t)buffer[7]);
        else
            return FIT_ERR_FORMAT;

        *result = ret;
        return FIT_OK;
    }

    return FIT_ERR_FORMAT;
}

static fit_error_t fit_decode_field(const uint8_t* buffer, const fit_field_definition_t* field, uint8_t architecture, fit_value_t* value) {
    if (!buffer || !field || !value)
        return FIT_ERR_INVALID_ARGUMENT;

    if (architecture != 0 && architecture != 1)
        return FIT_ERR_FORMAT;

    value->is_valid = 0;
    switch (field->base_type) {
        case FIT_BASE_TYPE_S8BIT: {
            if (field->size != 1)
                return FIT_ERR_UNSUPPORTED;

            uint64_t raw = 0;
            fit_error_t err = fit_decode_uint(buffer, 1, architecture, &raw);
            if (err != FIT_OK)
                return err;

            value->is_valid = (raw != 0x7F);
            value->base_type = field->base_type;
            value->value.signed_value = (raw < 0x80) ? (int64_t)raw : (int64_t)raw - 256;
        } break;

        case FIT_BASE_TYPE_ENUM:
        case FIT_BASE_TYPE_U8ZBIT:
        case FIT_BASE_TYPE_U8BIT: {
            if (field->size != 1)
                return FIT_ERR_UNSUPPORTED;

            uint64_t val = 0;
            fit_error_t err = fit_decode_uint(buffer, 1, architecture, &val);
            if (err != FIT_OK)
                return err;
            
            value->is_valid = field->base_type == FIT_BASE_TYPE_U8ZBIT ? (val != 0) : (val != 0xFF);
            value->base_type = field->base_type;
            value->value.unsigned_value = val;
        } break;

        case FIT_BASE_TYPE_S16BIT: {
            if (field->size != 2)
                return FIT_ERR_UNSUPPORTED;

            uint64_t raw = 0;
            fit_error_t err = fit_decode_uint(buffer, 2, architecture, &raw);
            if (err != FIT_OK)
                return err;

            value->is_valid = (raw != 0x7FFF);
            value->base_type = field->base_type;
            value->value.signed_value = (raw < 0x8000) ? (int64_t)raw : (int64_t)raw - 65536;
        } break;
        
        case FIT_BASE_TYPE_U16ZBIT:
        case FIT_BASE_TYPE_U16BIT: {
            if (field->size != 2)
                return FIT_ERR_UNSUPPORTED;

            uint64_t val = 0;
            fit_error_t err = fit_decode_uint(buffer, 2, architecture, &val);
            if (err != FIT_OK)
                return err;

            value->is_valid = field->base_type == FIT_BASE_TYPE_U16ZBIT ? (val != 0) : (val != 0xFFFF);
            value->base_type = field->base_type;
            value->value.unsigned_value = val;
        } break;

        case FIT_BASE_TYPE_S32BIT: {
            if (field->size != 4)
                return FIT_ERR_UNSUPPORTED;

            uint64_t raw = 0;
            fit_error_t err = fit_decode_uint(buffer, 4, architecture, &raw);
            if (err != FIT_OK)
                return err;

            value->is_valid = (raw != 0x7FFFFFFF);
            value->base_type = field->base_type;
            value->value.signed_value = (raw < 0x80000000) ? (int64_t)raw : (int64_t)raw - 4294967296LL;
        } break;
        
        case FIT_BASE_TYPE_U32ZBIT:
        case FIT_BASE_TYPE_U32BIT: {
            if (field->size != 4)
                return FIT_ERR_UNSUPPORTED;

            uint64_t val = 0;
            fit_error_t err = fit_decode_uint(buffer, 4, architecture, &val);
            if (err != FIT_OK)
                return err;

            value->is_valid = field->base_type == FIT_BASE_TYPE_U32ZBIT ? (val != 0) : (val != 0xFFFFFFFF);
            value->base_type = field->base_type;
            value->value.unsigned_value = val;
        } break;

        case FIT_BASE_TYPE_STRING: {
            value->value.str = malloc(field->size + 1);
            if (!value->value.str)
                return FIT_ERR_MEMORY;
            
            memcpy(value->value.str, buffer, field->size);
            value->value.str[field->size] = '\0';

            value->is_valid = (field->size > 0 && buffer[0] != '\0');
            value->base_type = field->base_type;
        } break;

        case FIT_BASE_TYPE_F32BIT: {
            if (field->size != 4)
                return FIT_ERR_UNSUPPORTED;

            uint64_t raw = 0;
            fit_error_t err = fit_decode_uint(buffer, 4, architecture, &raw);
            if (err != FIT_OK)
                return err;
            
            uint32_t bits = (uint32_t)raw;
            value->is_valid = (raw != 0xFFFFFFFF);
            value->base_type = field->base_type;
            memcpy(&value->value.float_value, &bits, sizeof(float));
        } break;
        default:
            return FIT_ERR_UNSUPPORTED;
    }

    return FIT_OK;
}

static void fit_value_free(fit_value_t* value) {
    if (!value)
        return;

    if (value->base_type == FIT_BASE_TYPE_STRING)
        free(value->value.str);

    *value = (fit_value_t){ 0 };
}

static uint32_t fit_expand_timestamp(uint32_t previous_timestamp, uint8_t offset) {
    uint32_t timestamp = (previous_timestamp & ~0x1Fu) | (uint32_t)(offset & 0x1F);

    if (timestamp < previous_timestamp)
        timestamp += 0x20u;

    return timestamp;
}

fit_record_header_t fit_parse_record_header(const fit_file_t* file) {
    uint8_t byte = 0;
    size_t bytes_read = fread(&byte, 1, 1, file->stream);
    fit_record_header_t header = {
        .type = FIT_INVALID,
        .data = 0,
        .local_number = 0,
    };

    if (bytes_read != 1)
        return header;

    if (byte & (1 << 7)) {
        header.type = FIT_TIMESTAMP;
        header.local_number = (byte >> 5) & 0x3;
        header.data = byte & 0x1F;
        return header;
    }

    if (byte & (1 << 6)) {
        header.type = FIT_DEFINITION;
        if (byte & (1 << 5))
            header.data = 1;
    } else {
        header.type = FIT_DATA;
    }
    
    header.local_number = byte & 0xF;

    return header;
}

fit_error_t fit_parse_header(fit_file_t* file, fit_header_t* header) {
    if (!file || !header || !file->stream)
        return FIT_ERR_HEADER;

    uint8_t buffer[14];
    size_t num = fread(buffer, 1, 1, file->stream);
    if (num != 1)
        return FIT_ERR_HEADER;
    
    header->header_size = buffer[0];
    if (header->header_size != 12 && header->header_size != 14)
        return FIT_ERR_HEADER;

    num = fread(buffer + 1, 1, header->header_size - 1, file->stream);
    if (num != header->header_size - 1)
        return FIT_ERR_HEADER;

    header->protocol_version = buffer[1];
    header->profile_version = (buffer[3] << 8) | buffer[2];
    header->data_size = ((uint32_t)buffer[7] << 24) |
                        ((uint32_t)buffer[6] << 16) |
                        ((uint32_t)buffer[5] << 8) |
                         (uint32_t)buffer[4];

    if (memcmp(buffer + 8, ".FIT", 4) != 0)
        return FIT_ERR_HEADER;

    if (header->header_size == 14)
        header->crc = ((uint16_t)buffer[13] << 8) | (uint16_t)buffer[12];
    else
        header->crc = 0;
    
    uint16_t crc = 0;
    for (uint8_t i = 0; i < 12; ++i) {
        crc = fit_crc_update(crc, buffer[i]);    
    }
    
    if (!fit_crc_check(header, crc))
        return FIT_ERR_HEADER;

    return FIT_OK;
}

fit_error_t fit_parse_definition(fit_file_t* file, fit_definition_t* definition, uint8_t has_developer_data) {
    if (!file || !file->stream || !definition)
        return FIT_ERR_INVALID_ARGUMENT;
    
    fit_error_t err = FIT_OK;
    
    uint8_t buffer[2];
    if (!fit_read_data(file->stream, buffer, 2)) {
        err = FIT_ERR_IO;
        goto parse_definitions_cleanup;
    }

    definition->architecture = buffer[1]; // ignore reserved byte

    uint8_t global_number_buff[2];
    if (!fit_read_data(file->stream, global_number_buff, 2)) {
        err = FIT_ERR_IO;
        goto parse_definitions_cleanup;
    }

    uint64_t global_number = 0;
    err = fit_decode_uint(global_number_buff, 2, definition->architecture, &global_number);
    if (err != FIT_OK)
        goto parse_definitions_cleanup;

    definition->global_number = (uint16_t)global_number;

    uint8_t num_fields = 0;
    if (!fit_read_data(file->stream, &num_fields, 1)) {
        err = FIT_ERR_IO;
        goto parse_definitions_cleanup;
    }

    definition->num_fields = num_fields;
    if (num_fields != 0) {
        definition->field_definitions = malloc(sizeof(fit_field_definition_t) * definition->num_fields);
        if (!definition->field_definitions) {
            err = FIT_ERR_MEMORY;
            goto parse_definitions_cleanup;
        }

        for (size_t i = 0; i < definition->num_fields; ++i) {
            uint8_t buffer[3]; 
            if (!fit_read_data(file->stream, buffer, 3)) {
                err = FIT_ERR_IO;
                goto parse_definitions_cleanup;
            }

            definition->field_definitions[i].field_number = buffer[0];
            definition->field_definitions[i].size = buffer[1];
            definition->field_definitions[i].base_type = buffer[2];
        }
    }

    if (has_developer_data) {
        uint8_t count = 0;
        if (!fit_read_data(file->stream, &count, 1)) {
            err = FIT_ERR_IO;
            goto parse_definitions_cleanup;
        }

        definition->num_dev_fields = count;
        if (count != 0) {
            definition->developer_definitions = malloc(sizeof(fit_dev_definition_t) * definition->num_dev_fields);
            if (!definition->developer_definitions) {
                err = FIT_ERR_MEMORY;
                goto parse_definitions_cleanup;
            }

            for (size_t i = 0; i < definition->num_dev_fields; ++i) {
                uint8_t buffer[3]; 
                if (!fit_read_data(file->stream, buffer, 3)) {
                    err = FIT_ERR_IO;
                    goto parse_definitions_cleanup;
                }

                definition->developer_definitions[i].dev_number = buffer[0];
                definition->developer_definitions[i].size = buffer[1];
                definition->developer_definitions[i].dev_idx = buffer[2];
            }
        } 
        
    }

    definition->is_valid = 1;
    return FIT_OK;

parse_definitions_cleanup:
    if (definition->field_definitions) {
        free(definition->field_definitions);
        definition->field_definitions = NULL;
    }

    if (definition->developer_definitions) {
        free(definition->developer_definitions);
        definition->developer_definitions = NULL;
    }

    *definition = (fit_definition_t){0};

    return err;
}

fit_error_t fit_parse_data(fit_file_t* file, const fit_definition_t* definition, const fit_record_header_t* record_header) {
    if (!file || !file->stream || !definition || !record_header)
        return FIT_ERR_INVALID_ARGUMENT;

    uint32_t timestamp = file->previous_timestamp;
    uint8_t has_previous_timestamp = file->has_previous_timestamp;
    uint8_t compressed = (record_header->type == FIT_TIMESTAMP);
    
    if (compressed) {
        timestamp = fit_expand_timestamp(file->previous_timestamp, record_header->data);
        has_previous_timestamp = 1;
    }

    
    fit_record_t record = { 0 };
    fit_session_t session = { 0 };
    fit_file_id_t file_id = { 0 };
    fit_lap_t lap = { 0 };
    fit_event_t event = { 0 };

    if (compressed) {
        switch (definition->global_number) {
            case FIT_GLOBAL_RECORD: {
                record.timestamp = timestamp;
                record.valid_fields |= FIT_RECORD_TIMESTAMP;
            } break;

            case FIT_GLOBAL_SESSION: {
                session.timestamp = timestamp;
                session.valid_fields |= FIT_SESSION_TIMESTAMP;
            } break;

            case FIT_GLOBAL_LAP: {
                lap.timestamp = timestamp;
                lap.valid_fields |= FIT_LAP_TIMESTAMP;
            } break;

            case FIT_GLOBAL_EVENT: {
                event.timestamp = timestamp;
                event.valid_fields |= FIT_EVENT_TIMESTAMP;
            } break;
        }
    } 

    for (size_t i = 0; i < definition->num_fields; ++i) {
        const fit_field_definition_t* field = &definition->field_definitions[i];
        
        if (field->size == 0)
            continue;
        
        // timestamp was given in a compressed header
        if (compressed && field->field_number == FIT_FIELD_TIMESTAMP)
            continue;
        
        uint8_t buffer[255];
        if (!fit_read_data(file->stream, buffer, field->size))
            return FIT_ERR_IO;
        
        fit_value_t value = { 0 };

        fit_error_t err = fit_decode_field(buffer, field, definition->architecture, &value);
        
        if (err == FIT_ERR_UNSUPPORTED) {
            fit_value_free(&value);
            continue;
        }

        if (err != FIT_OK) {
            fit_value_free(&value);
            return err;
        }

        if (!compressed && field->field_number == FIT_FIELD_TIMESTAMP && value.is_valid && value.base_type == FIT_BASE_TYPE_U32BIT) {
            timestamp = (uint32_t)value.value.unsigned_value;
            has_previous_timestamp = 1;
        }
        
        switch(definition->global_number) {
            case FIT_GLOBAL_FILE_ID: {
                err = fit_interpret_file_id_field(&file_id, field, &value);
            } break;

            case FIT_GLOBAL_SESSION: {
                err = fit_interpret_session_field(&session, field, &value);
            } break;

            case FIT_GLOBAL_LAP: {
                err = fit_interpret_lap_field(&lap, field, &value);
            } break;
            
            case FIT_GLOBAL_RECORD: {
                err = fit_interpret_record_field(&record, field, &value);
            } break;

            case FIT_GLOBAL_EVENT: {
                err = fit_interpret_event_field(&event, field, &value);
            } break;

            case FIT_GLOBAL_ACTIVITY: break;
        }

        fit_value_free(&value);

        if (err != FIT_OK)
            return err;
    }

    for (size_t i = 0; i < definition->num_dev_fields; ++i) {
        const fit_dev_definition_t* dev = &definition->developer_definitions[i];
        
        if (dev->size == 0)
            continue;

        uint8_t buffer[255];
        if (!fit_read_data(file->stream, buffer, dev->size))
            return FIT_ERR_IO;

        // TODO: parse developer data
    }

    switch (definition->global_number) {
        case FIT_GLOBAL_FILE_ID: {
            file->file_id = file_id;
        } break;

        case FIT_GLOBAL_LAP: {
            if (!fit_lap_append(file, &lap))
                return FIT_ERR_MEMORY;
        } break;

        case FIT_GLOBAL_RECORD: {
            if (!fit_record_append(file, &record))
                return FIT_ERR_MEMORY;
        } break;

        case FIT_GLOBAL_SESSION: {
            if (!fit_session_append(file, &session))
                return FIT_ERR_MEMORY;
        } break;

        case FIT_GLOBAL_EVENT: {
            if (!fit_event_append(file, &event))
                return FIT_ERR_MEMORY;
        } break;

        default: break;
    }

    file->previous_timestamp = timestamp;
    file->has_previous_timestamp = has_previous_timestamp;

    return FIT_OK;
}

fit_error_t fit_validate_file_crc(FILE* stream, uint64_t data_end) {
    if (!stream)
        return FIT_ERR_INVALID_ARGUMENT;
    
    if (fseek(stream, 0, SEEK_SET) != 0)
        return FIT_ERR_IO;
    
    uint16_t crc = 0;
    for (uint64_t i = 0; i < data_end; ++i) {
        int byte = fgetc(stream);
        if (byte == EOF)
            return FIT_ERR_IO;

        crc = fit_crc_update(crc, (uint8_t)byte);
    }

    int low = fgetc(stream);
    int high = fgetc(stream);

    if (low == EOF || high == EOF)
        return FIT_ERR_IO;

    uint16_t stored_crc = (uint16_t)((uint16_t)low | ((uint16_t)high << 8));
    if (crc != stored_crc)
        return FIT_ERR_FORMAT;

    return FIT_OK;
}
