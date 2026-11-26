#include "fit.h"
#include <stdio.h>

static void print_session_data(const fit_session_t* session, size_t session_idx) {
    printf("Session %zu:\n", session_idx);

    if (session->valid_fields & FIT_SESSION_SPORT)
        printf("\tSport: %u\n", session->sport);

    if (session->valid_fields & FIT_SESSION_TOTAL_DISTANCE)
        printf("\tTotal Distance: %f\n", session->total_distance);

    if (session->valid_fields & FIT_SESSION_TOTAL_TIMER_TIME)
        printf("\tTimer Time: %f\n", session->total_timer_time);

    if (session->valid_fields & FIT_SESSION_AVG_HEART_RATE)
        printf("\tAverage Heart Rate: %u\n", session->avg_heart_rate);
}

static void print_record_data(const fit_record_t* record, size_t record_idx) {
    printf("Record %zu:\n", record_idx);

    if (record->valid_fields & FIT_RECORD_TIMESTAMP)
        printf("\tTimestamp: %u\n", record->timestamp);

    if (record->valid_fields & FIT_RECORD_HEART_RATE)
        printf("\tHeart Rate: %u\n", record->heart_rate);

    if (record->valid_fields & FIT_RECORD_DISTANCE)
        printf("\tDistance: %f\n", record->distance);
}

int main(void) {
    fit_file_t* file = fit_open("tests/activity.fit");
    if (!file) {
        perror("fit_open");
        printf("Opening Failed\n");
        return 0;
    }

    fit_error_t ret = fit_parse(file);
    if (ret != FIT_OK) {
        printf("Parsing Failed\n");
        printf("ERR: %d\n", ret);
        fit_close(file);
        return 0;
    }
    
    printf("Records Parsed: %zu\n", fit_record_count(file));
    printf("Sessions Parsed: %zu\n", fit_session_count(file));
    
    for (size_t i = 0; i < fit_session_count(file); ++i) {
        const fit_session_t* session = fit_get_session(file, i);
        print_session_data(session, i);
    }

    const fit_record_t* first_record = fit_get_record(file, 0);
    const fit_record_t* last_record = fit_get_record(file, fit_record_count(file) - 1);

    print_record_data(first_record, 0);
    print_record_data(last_record, fit_record_count(file) - 1);

    fit_close(file);
}
