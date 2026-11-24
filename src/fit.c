#include "fit.h"
#include "fit_intern.h"
#include "fit_reader.h"
#include <stdlib.h>
#include <stdio.h>


static int fit_records_realloc(fit_file_t* file) {
    file->records = realloc(file->records, sizeof(fit_record_t) * file->record_capacity * 2);
    if (!file->records)
        return -1;

    file->record_capacity *= 2;
    return 0;
}

fit_file_t* fit_open(const char* pathname) {
    FILE* stream = fopen(pathname, "r");
    if (!stream)
        return NULL;

    struct fit_file* file = malloc(sizeof(struct fit_file));
    if (!file) {
        fclose(stream);
        return NULL;
    }
    
    file->stream = stream;
    file->records = malloc(sizeof(fit_record_t) * 10);
    if (!file->records) {
        fclose(stream);
        free(file);
        return NULL;
    }
    
    file->record_count = 0;
    file->record_capacity = 10;

    return file;
}

fit_error_t fit_parse(fit_file_t* file) {
    fit_header_t header = { 0 };
    fit_error_t err = fit_parse_header(file, &header);
    if (err != FIT_OK)
        return err;

    fit_record_header_t record_header = fit_parse_record_header(file);
    if (record_header.type == FIT_INVALID)
        return FIT_ERR_FORMAT;
    
    if (record_header.type == FIT_DEFINITION) {
        fit_definition_t def = { 0 };
        err = fit_parse_definition(file, &def, record_header.data);
        if (err != FIT_OK)
            return err;

        printf("%d\n", def.num_fields);
    }
    

    return FIT_OK;
}

size_t fit_record_count(const fit_file_t* file);
const fit_record_t* fit_get_record(const fit_file_t* file, size_t idx);

void fit_close(fit_file_t* file) {
    if (!file)
        return;

    free(file->records);
    fclose(file->stream);
    free(file);
}


