#ifndef INCLUDE_FIT_INTERN_H_
#define INCLUDE_FIT_INTERN_H_

#include <stdio.h>
#include <stddef.h>
#include "fit.h"

struct fit_file {
    FILE* stream;
    fit_record_t* records;
    size_t record_count;
    size_t record_capacity;
};

#endif
