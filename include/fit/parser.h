#ifndef INCLUDE_FIT_PARSER_H_
#define INCLUDE_FIT_PARSER_H_

#include "fit/fit_defs.h"
#include "intern/fit_record.h"
#include "intern/fit_session.h"
#include "intern/fit_file_id.h"
#include "intern/fit_lap.h"
#include "intern/fit_event.h"
#include <stddef.h>
#include <stdint.h>

typedef struct fit_file fit_file_t;


fit_file_t* fit_open(const char* pathname);
fit_error_t fit_parse(fit_file_t* file);
const fit_file_id_t* fit_get_file_id(const fit_file_t* file);
size_t fit_record_count(const fit_file_t* file);
const fit_record_t* fit_get_record(const fit_file_t* file, size_t idx);
size_t fit_session_count(const fit_file_t* file);
const fit_session_t* fit_get_session(const fit_file_t* file, size_t idx);
size_t fit_lap_count(const fit_file_t* file);
const fit_lap_t* fit_get_lap(const fit_file_t* file, size_t idx);
size_t fit_event_count(const fit_file_t* file);
const fit_event_t* fit_get_event(const fit_file_t* file, size_t idx);
void fit_close(fit_file_t* file);

#endif
