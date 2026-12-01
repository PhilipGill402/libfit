#include "fit/parser.h"
#include "intern/fit_intern.h"
#include "intern/fit_reader.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


static void fit_definition_free(fit_definition_t* def) {
    free(def->field_definitions);
    free(def->developer_definitions);
    memset(def, 0, sizeof(fit_definition_t));
}

fit_file_t* fit_open(const char* pathname) {
    fit_file_t* file = NULL; 
    FILE* stream = fopen(pathname, "r");
    if (!stream)
        goto fit_open_cleanup;

    file = calloc(1, sizeof(fit_file_t));
    if (!file)
        goto fit_open_cleanup;

    file->stream = stream;

    file->file_id = (fit_file_id_t){ 0 };
    
    file->records = malloc(sizeof(fit_record_t) * 10);
    if (!file->records)
        goto fit_open_cleanup;
    
    file->record_count = 0;
    file->record_capacity = 10;

    file->sessions = malloc(sizeof(fit_session_t) * 3);
    if (!file->sessions)
        goto fit_open_cleanup;

    file->session_count = 0;
    file->session_capacity = 3;

    file->laps = malloc(sizeof(fit_lap_t) * 10);
    if (!file->laps)
        goto fit_open_cleanup;

    file->lap_count = 0;
    file->lap_capacity = 10;

    file->events = malloc(sizeof(fit_event_t) * 10);
    if (!file->events)
        goto fit_open_cleanup;

    file->event_count = 0;
    file->event_capacity = 10;

    return file;

fit_open_cleanup:
    if (stream)
        fclose(stream);
    
    if (file) {
        free(file->records);
        free(file->sessions);
        free(file->laps);
        free(file->events);
        free(file);
    }

    return NULL;
}

fit_error_t fit_parse(fit_file_t* file) {
    fit_header_t header = { 0 };
    fit_definition_t defs[16] = { 0 };
    uint8_t defined_defs[16] = { 0 };
    fit_error_t err = fit_parse_header(file, &header);
    if (err != FIT_OK)
        goto parse_cleanup;

    uint64_t data_end = (uint64_t)header.header_size + header.data_size;
    while (1) {
        int64_t pos = ftell(file->stream);
        if (pos < 0) {
            err = FIT_ERR_IO;
            goto parse_cleanup;
        }

        if ((uint64_t)pos >= data_end)
            break;

        fit_record_header_t record_header = fit_parse_record_header(file);
        if (record_header.type == FIT_INVALID) {
            err = FIT_ERR_FORMAT;
            goto parse_cleanup;
        }

        if (record_header.type == FIT_DEFINITION) {
            fit_definition_t temp = { 0 };
            err = fit_parse_definition(file, &temp, record_header.data);
            if (err != FIT_OK) {
                printf("DEFINITION: %d\n", err);
                goto parse_cleanup;
            }
            
            fit_definition_free(&defs[record_header.local_number]);
            defs[record_header.local_number] = temp;
            defined_defs[record_header.local_number] = 1;
        } else if (record_header.type == FIT_DATA || record_header.type == FIT_TIMESTAMP) {
            if (!defined_defs[record_header.local_number]) {
                err = FIT_ERR_FORMAT;
                goto parse_cleanup;
            }

            const fit_definition_t* def = &defs[record_header.local_number];
            err = fit_parse_data(file, def, &record_header);
            if (err != FIT_OK) {
                printf("DATA: %d\n", err);
                printf("record_header.type: %d\n", record_header.type);
                goto parse_cleanup;
            }
        }
    }

    err = fit_validate_file_crc(file->stream, data_end);

parse_cleanup:
    for (size_t i = 0; i < 16; ++i)
        fit_definition_free(&defs[i]);

    return err;
}

const fit_file_id_t* fit_get_file_id(const fit_file_t* file) {
    return &file->file_id;
}

size_t fit_record_count(const fit_file_t* file) {
    return file->record_count;
}

const fit_record_t* fit_get_record(const fit_file_t* file, size_t idx) {
    if (!file || idx >= file->record_count)
        return NULL;

    return &file->records[idx];
}

size_t fit_session_count(const fit_file_t* file) {
    return file->session_count;
}

const fit_session_t* fit_get_session(const fit_file_t* file, size_t idx) {
    if (!file || idx >= file->session_count)
        return NULL;

    return &file->sessions[idx];
}

size_t fit_lap_count(const fit_file_t* file) {
    return file->lap_count;
}

const fit_lap_t* fit_get_lap(const fit_file_t* file, size_t idx) {
    if (!file || idx >= file->lap_count)
        return NULL;

    return &file->laps[idx];
}

size_t fit_event_count(const fit_file_t* file) {
    return file->event_count;
}

const fit_event_t* fit_get_event(const fit_file_t* file, size_t idx) {
    if (!file || idx >= file->event_count)
        return NULL;

    return &file->events[idx];
}

void fit_close(fit_file_t* file) {
    if (!file)
        return;

    if (file->file_id.valid_fields & FIT_FILE_ID_FIELD_PRODUCT_NAME)
        free(file->file_id.product_name);

    free(file->records);
    free(file->sessions);
    free(file->events);
    free(file->laps);
    fclose(file->stream);
    free(file);
}


