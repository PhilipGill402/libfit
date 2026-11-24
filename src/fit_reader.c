#include "fit_reader.h"
#include "fit_intern.h"
#include <stdlib.h>
#include <string.h>

static const uint16_t crc_table[16] = {
    0x0000, 0xCC01, 0xD801, 0x1400,
    0xF001, 0x3C00, 0x2800, 0xE401,
    0xA001, 0x6C00, 0x7800, 0xB401,
    0x5000, 0x9C01, 0x8801, 0x4400
};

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


