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

static void print_file_id(const fit_file_id_t* file_id) {
    printf("File ID:\n");
    
    if (file_id->valid_fields & FIT_FILE_ID_TYPE)
        printf("\tType: %u\n", file_id->type);

    if (file_id->valid_fields & FIT_FILE_ID_MANUFACTURER)
        printf("\tManufacturer: %u\n", file_id->manufacturer);

    if (file_id->valid_fields & FIT_FILE_ID_PRODUCT)
        printf("\tProduct: %u\n", file_id->product);

    if (file_id->valid_fields & FIT_FILE_ID_SERIAL_NUMBER)
        printf("\tSerial Number: %u\n", file_id->serial_number);

    if (file_id->valid_fields & FIT_FILE_ID_TIME_CREATED)
        printf("\tTime Created: %u\n", file_id->time_created);

    if (file_id->valid_fields & FIT_FILE_ID_NUMBER)
        printf("\tNumber: %u\n", file_id->number);

    if (file_id->valid_fields & FIT_FILE_ID_PRODUCT_NAME)
        printf("\tProduct Name: %s\n", file_id->product_name);
}

static void print_lap_data(const fit_lap_t* lap, size_t i) {
    if (!lap)
        return;

    printf("Lap %zu:\n", i);

    if (lap->valid_fields & FIT_LAP_MESSAGE_INDEX)
        printf("\tMessage Index: %u\n", (unsigned)lap->message_index);

    if (lap->valid_fields & FIT_LAP_TIMESTAMP)
        printf("\tTimestamp: %u\n", (unsigned)lap->timestamp);

    if (lap->valid_fields & FIT_LAP_START_TIME)
        printf("\tStart Time: %u\n", (unsigned)lap->start_time);

    if (lap->valid_fields & FIT_LAP_TOTAL_ELAPSED_TIME)
        printf("\tElapsed Time: %.2f s\n", lap->total_elapsed_time);

    if (lap->valid_fields & FIT_LAP_TOTAL_TIMER_TIME)
        printf("\tTimer Time: %.2f s\n", lap->total_timer_time);

    if (lap->valid_fields & FIT_LAP_TOTAL_DISTANCE)
        printf("\tDistance: %.2f m\n", lap->total_distance);

    if (lap->valid_fields & FIT_LAP_TOTAL_CALORIES)
        printf("\tCalories: %u kcal\n", (unsigned)lap->total_calories);

    if (lap->valid_fields & FIT_LAP_AVG_SPEED)
        printf("\tAverage Speed: %.3f m/s\n", lap->avg_speed);

    if (lap->valid_fields & FIT_LAP_MAX_SPEED)
        printf("\tMaximum Speed: %.3f m/s\n", lap->max_speed);

    if (lap->valid_fields & FIT_LAP_AVG_HEART_RATE)
        printf("\tAverage Heart Rate: %u bpm\n", (unsigned)lap->avg_heart_rate);

    if (lap->valid_fields & FIT_LAP_MAX_HEART_RATE)
        printf("\tMaximum Heart Rate: %u bpm\n", (unsigned)lap->max_heart_rate);

    if (lap->valid_fields & FIT_LAP_AVG_CADENCE)
        printf("\tAverage Cadence: %u\n", (unsigned)lap->avg_cadence);

    if (lap->valid_fields & FIT_LAP_MAX_CADENCE)
        printf("\tMaximum Cadence: %u\n", (unsigned)lap->max_cadence);

    if (lap->valid_fields & FIT_LAP_AVG_POWER)
        printf("\tAverage Power: %u W\n", (unsigned)lap->avg_power);

    if (lap->valid_fields & FIT_LAP_MAX_POWER)
        printf("\tMaximum Power: %u W\n", (unsigned)lap->max_power);

    if (lap->valid_fields & FIT_LAP_NORMALIZED_POWER)
        printf("\tNormalized Power: %u W\n", (unsigned)lap->normalized_power);

    if (lap->valid_fields & FIT_LAP_TOTAL_ASCENT)
        printf("\tTotal Ascent: %u m\n", (unsigned)lap->total_ascent);

    if (lap->valid_fields & FIT_LAP_TOTAL_DESCENT)
        printf("\tTotal Descent: %u m\n", (unsigned)lap->total_descent);

    if (lap->valid_fields & FIT_LAP_INTENSITY)
        printf("\tIntensity: %u\n", (unsigned)lap->intensity);

    if (lap->valid_fields & FIT_LAP_LAP_TRIGGER)
        printf("\tLap Trigger: %u\n", (unsigned)lap->lap_trigger);

    if (lap->valid_fields & FIT_LAP_SPORT)
        printf("\tSport: %u\n", (unsigned)lap->sport);
}

static void print_event_data(const fit_event_t* event, size_t i) {
    if (!event)
        return;

    printf("Event %zu:\n", i);

    if (event->valid_fields & FIT_EVENT_TIMESTAMP)
        printf("\tTimestamp: %u\n", (unsigned)event->timestamp);

    if (event->valid_fields & FIT_EVENT_EVENT)
        printf("\tEvent: %u\n", (unsigned)event->event);

    if (event->valid_fields & FIT_EVENT_EVENT_TYPE)
        printf("\tEvent Type: %u\n", (unsigned)event->event_type);

    if (event->valid_fields & FIT_EVENT_DATA16)
        printf("\tData16: %u\n", (unsigned)event->data16);

    if (event->valid_fields & FIT_EVENT_DATA)
        printf("\tData: %u\n", (unsigned)event->data);

    if (event->valid_fields & FIT_EVENT_EVENT_GROUP)
        printf("\tEvent Group: %u\n", (unsigned)event->event_group);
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
    printf("Laps Parsed: %zu\n", fit_lap_count(file));
    printf("Events Parsed: %zu\n", fit_event_count(file));

    const fit_file_id_t* file_id = fit_get_file_id(file);
    print_file_id(file_id);
    
    for (size_t i = 0; i < fit_session_count(file); ++i) {
        const fit_session_t* session = fit_get_session(file, i);
        print_session_data(session, i);
    }

    const fit_record_t* first_record = fit_get_record(file, 0);
    const fit_record_t* last_record = fit_get_record(file, fit_record_count(file) - 1);

    print_record_data(first_record, 0);
    print_record_data(last_record, fit_record_count(file) - 1);

    for (size_t i = 0; i < fit_lap_count(file); ++i) {
        const fit_lap_t* lap = fit_get_lap(file, i);
        print_lap_data(lap, i);
    }

    for (size_t i = 0; i < fit_event_count(file); ++i) {
        const fit_event_t* event = fit_get_event(file, i);
        print_event_data(event, i);
    }

    fit_close(file);
}
