#ifndef INCLUDE_INTERN_FIT_READER_H_
#define INCLUDE_INTERN_FIT_READER_H_

#include <stdint.h>
#include <stdio.h>
#include "fit/fit_defs.h"

typedef struct fit_file fit_file_t;
typedef struct fit_record_header fit_record_header_t;
typedef struct fit_definition fit_definition_t;

typedef struct fit_header {
    uint8_t header_size;
    uint8_t protocol_version;
    uint16_t profile_version;
    uint32_t data_size;
    uint16_t crc;
} fit_header_t;

fit_error_t fit_parse_header(fit_file_t* file, fit_header_t* header);
fit_record_header_t fit_parse_record_header(const fit_file_t* file);
fit_error_t fit_parse_definition(fit_file_t* file, fit_definition_t* definition, uint8_t has_developer_data);
fit_error_t fit_parse_data(fit_file_t* file, const fit_definition_t* definition, const fit_record_header_t* record_header);
fit_error_t fit_validate_file_crc(FILE* stream, uint64_t data_end);

#endif
