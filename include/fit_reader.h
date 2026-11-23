#ifndef INCLUDE_FIT_READER_H_
#define INCLUDE_FIT_READER_H_

#include <stdint.h>
#include "fit_defs.h"
#include "fit_intern.h"

typedef struct fit_header {
    uint8_t header_size;
    uint8_t protocol_version;
    uint16_t profile_version;
    uint32_t data_size;
    uint16_t crc;
} fit_header_t;

fit_error_t fit_parse_header(fit_file_t* file, fit_header_t* header);

#endif
