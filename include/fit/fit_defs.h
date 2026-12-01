#ifndef INCLUDE_FIT_FIT_DEFS_H_
#define INCLUDE_FIT_FIT_DEFS_H_

typedef enum {
    FIT_OK = 0,
    FIT_ERR_IO,
    FIT_ERR_MEMORY,
    FIT_ERR_HEADER,
    FIT_ERR_CRC,
    FIT_ERR_FORMAT,
    FIT_ERR_INVALID_ARGUMENT,
    FIT_ERR_UNSUPPORTED
} fit_error_t;

#endif
