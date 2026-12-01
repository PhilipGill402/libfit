/*
 * Black-box integration tests for libfit's public API.
 * Run from the project root with: make test
 * Fixtures are stored in tests/activities/.
 * All expected measurements are independently encoded in the FIT files.
 *
 * IMPORTANT: Some tests intentionally fail if CRC and malformed-file checks
 * have not been implemented yet. Failed tests are not skipped.
 */
#include "fit/parser.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define ACTIVITY(name) "tests/activities/" name
#define CHECK(condition) do {                                          \
    if (!(condition)) {                                                \
        fprintf(stderr, "    FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return false;                                                   \
    }                                                                  \
} while (0)
#define NEAR(actual, expected) (fabs((double)(actual) - (double)(expected)) < 0.0001)

static fit_file_t *open_parsed(const char *path) {
    fit_file_t *f = fit_open(path);
    if (!f) {
        fprintf(stderr, "Failed to open: %s\n", path);
        return NULL;
    }

    fit_error_t err = fit_parse(f);

    if (err != FIT_OK) {
        fprintf(stderr,
            "Failed to parse: %s (error=%d)\n",
            path, err);

        fit_close(f);
        return NULL;
    }

    return f;
}

static bool test_basic_counts(void) {
    fit_file_t *f = open_parsed(ACTIVITY("basic_all.fit"));
    CHECK(f != NULL);
    bool ok = fit_record_count(f) == 2 && fit_session_count(f) == 1 &&
              fit_lap_count(f) == 1 && fit_event_count(f) == 3 &&
              fit_get_file_id(f) != NULL;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_basic_records(void) {
    fit_file_t *f = open_parsed(ACTIVITY("basic_all.fit"));
    CHECK(f != NULL);
    const fit_record_t *a = fit_get_record(f, 0);
    const fit_record_t *b = fit_get_record(f, 1);
    bool ok = a && b &&
              (a->valid_fields & FIT_RECORD_TIMESTAMP) &&
              (b->valid_fields & FIT_RECORD_TIMESTAMP) &&
              a->timestamp == 1000 && b->timestamp == 1005 &&
              (a->valid_fields & FIT_RECORD_HEART_RATE) &&
              (b->valid_fields & FIT_RECORD_HEART_RATE) &&
              a->heart_rate == 140 && b->heart_rate == 145 &&
              (a->valid_fields & FIT_RECORD_DISTANCE) &&
              (b->valid_fields & FIT_RECORD_DISTANCE) &&
              NEAR(a->distance, 0.0) && NEAR(b->distance, 50.25) &&
              NEAR(a->speed, 3.5) && NEAR(b->speed, 4.0) &&
              a->power == 210 && b->power == 230;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_basic_session_lap(void) {
    fit_file_t *f = open_parsed(ACTIVITY("basic_all.fit"));
    CHECK(f != NULL);
    const fit_session_t *s = fit_get_session(f, 0);
    const fit_lap_t *l = fit_get_lap(f, 0);
    bool ok = s && l &&
              (s->valid_fields & FIT_SESSION_TOTAL_DISTANCE) &&
              (s->valid_fields & FIT_SESSION_TOTAL_TIMER_TIME) &&
              (l->valid_fields & FIT_LAP_TOTAL_DISTANCE) &&
              (l->valid_fields & FIT_LAP_TOTAL_TIMER_TIME) &&
              NEAR(s->total_distance, 50.25) && NEAR(s->total_timer_time, 3.0) &&
              NEAR(l->total_distance, 50.25) && NEAR(l->total_timer_time, 3.0) &&
              l->total_calories == 15 && s->total_calories == 15;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_timer_events(void) {
    fit_file_t *f = open_parsed(ACTIVITY("basic_all.fit"));
    CHECK(f != NULL);
    const uint32_t times[] = {1000, 1001, 1003};
    const uint8_t types[] = {0, 1, 0};
    bool ok = fit_event_count(f) == 3;
    for (size_t i = 0; ok && i < 3; i++) {
        const fit_event_t *e = fit_get_event(f, i);
        ok = e && (e->valid_fields & FIT_EVENT_TIMESTAMP) &&
             (e->valid_fields & FIT_EVENT_EVENT) &&
             (e->valid_fields & FIT_EVENT_EVENT_TYPE) &&
             e->timestamp == times[i] && e->event == 0 && e->event_type == types[i];
    }
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_file_id(void) {
    fit_file_t *f = open_parsed(ACTIVITY("basic_all.fit"));
    CHECK(f != NULL);
    const fit_file_id_t *id = fit_get_file_id(f);
    bool ok = id &&
              (id->valid_fields & FIT_FILE_ID_TYPE) && id->type == 4 &&
              (id->valid_fields & FIT_FILE_ID_MANUFACTURER) && id->manufacturer == 1 &&
              (id->valid_fields & FIT_FILE_ID_PRODUCT) && id->product == 123 &&
              (id->valid_fields & FIT_FILE_ID_TIME_CREATED) && id->time_created == 1000;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_two_laps(void) {
    fit_file_t *f = open_parsed(ACTIVITY("two_laps.fit"));
    CHECK(f != NULL);
    const fit_lap_t *a = fit_get_lap(f, 0);
    const fit_lap_t *b = fit_get_lap(f, 1);
    bool ok = fit_lap_count(f) == 2 && a && b &&
              a->message_index == 0 && b->message_index == 1 &&
              NEAR(a->total_distance, 100.0) && NEAR(b->total_distance, 100.0) &&
              NEAR(a->total_timer_time, 5.0) && NEAR(b->total_timer_time, 5.0);
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_compressed_timestamps(void) {
    fit_file_t *f = open_parsed(ACTIVITY("compressed.fit"));
    CHECK(f != NULL);
    const uint32_t expected_times[] = {1023, 1025, 1027};
    const uint8_t expected_hr[] = {140, 142, 144};
    bool ok = fit_record_count(f) == 3;
    for (size_t i = 0; ok && i < 3; i++) {
        const fit_record_t *r = fit_get_record(f, i);
        ok = r && (r->valid_fields & FIT_RECORD_TIMESTAMP) &&
             r->timestamp == expected_times[i] && r->heart_rate == expected_hr[i];
    }
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_big_endian(void) {
    fit_file_t *f = open_parsed(ACTIVITY("big_endian.fit"));
    CHECK(f != NULL);
    const fit_record_t *r = fit_get_record(f, 0);
    bool ok = fit_record_count(f) == 1 && r &&
              r->timestamp == 2000 && r->heart_rate == 158 && r->power == 300;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_definition_replacement(void) {
    fit_file_t *f = open_parsed(ACTIVITY("redefinition.fit"));
    CHECK(f != NULL);
    const fit_record_t *r = fit_get_record(f, 0);
    const fit_event_t *e = fit_get_event(f, 0);
    bool ok = fit_record_count(f) == 1 && fit_event_count(f) == 1 &&
              r && r->heart_rate == 150 &&
              e && e->event == 0 && e->event_type == 1;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_unknown_developer_field(void) {
    fit_file_t *f = open_parsed(ACTIVITY("unknown_developer.fit"));
    CHECK(f != NULL);
    const fit_record_t *r = fit_get_record(f, 0);
    bool ok = fit_record_count(f) == 1 && r &&
              r->timestamp == 1010 && r->heart_rate == 155;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_invalid_sentinels(void) {
    fit_file_t *f = open_parsed(ACTIVITY("invalid_values.fit"));
    CHECK(f != NULL);
    const fit_record_t *r = fit_get_record(f, 0);
    bool ok = r && !(r->valid_fields & FIT_RECORD_HEART_RATE) &&
              (r->valid_fields & FIT_RECORD_DISTANCE) && NEAR(r->distance, 0.0);
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_optional_file_id(void) {
    fit_file_t *f = open_parsed(ACTIVITY("file_id_optional.fit"));
    CHECK(f != NULL);
    const fit_file_id_t *id = fit_get_file_id(f);
    bool ok = id && (id->valid_fields & FIT_FILE_ID_TYPE) && id->type == 4 &&
              !(id->valid_fields & FIT_FILE_ID_SERIAL_NUMBER) &&
              (id->valid_fields & FIT_FILE_ID_PRODUCT_NAME) &&
              id->product_name && strcmp(id->product_name, "Test Watch") == 0;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool test_getters_bounds(void) {
    fit_file_t *f = open_parsed(ACTIVITY("basic_all.fit"));
    CHECK(f != NULL);
    bool ok = fit_get_record(f, fit_record_count(f)) == NULL &&
              fit_get_session(f, fit_session_count(f)) == NULL &&
              fit_get_lap(f, fit_lap_count(f)) == NULL &&
              fit_get_event(f, fit_event_count(f)) == NULL;
    fit_close(f);
    CHECK(ok);
    return true;
}

static bool rejects(const char *path) {
    fit_file_t *f = fit_open(path);
    if (!f) return true;  // Rejected during open; also acceptable.
    fit_error_t err = fit_parse(f);
    fit_close(f);
    return err != FIT_OK;
}
static bool test_bad_signature(void) { CHECK(rejects(ACTIVITY("bad_signature.fit"))); return true; }
static bool test_truncated(void) { CHECK(rejects(ACTIVITY("truncated.fit"))); return true; }
static bool test_undefined_local(void) { CHECK(rejects(ACTIVITY("undefined_local.fit"))); return true; }
static bool test_short_payload(void) { CHECK(rejects(ACTIVITY("short_payload.fit"))); return true; }
static bool test_bad_header_crc(void) { CHECK(rejects(ACTIVITY("bad_header_crc.fit"))); return true; }
static bool test_bad_file_crc(void) { CHECK(rejects(ACTIVITY("bad_crc.fit"))); return true; }

typedef bool (*test_fn)(void);
typedef struct { const char *name; test_fn func; } test_case_t;

int main(void) {
    const test_case_t tests[] = {
        {"basic message counts", test_basic_counts},
        {"record decoding and scales", test_basic_records},
        {"session and lap summary", test_basic_session_lap},
        {"timer start/stop events", test_timer_events},
        {"file ID metadata", test_file_id},
        {"multiple laps", test_two_laps},
        {"compressed timestamp rollover", test_compressed_timestamps},
        {"big-endian and 12-byte header", test_big_endian},
        {"local definition replacement", test_definition_replacement},
        {"unknown developer fields", test_unknown_developer_field},
        {"invalid vs zero measurements", test_invalid_sentinels},
        {"zero-invalid serial and product string", test_optional_file_id},
        {"getter bounds", test_getters_bounds},
        {"reject invalid FIT signature", test_bad_signature},
        {"reject truncated FIT file", test_truncated},
        {"reject undefined local message", test_undefined_local},
        {"reject too-short message payload", test_short_payload},
        {"reject invalid header CRC", test_bad_header_crc},
        {"reject invalid file CRC", test_bad_file_crc},
    };
    unsigned passed = 0;
    const size_t ntests = sizeof tests / sizeof tests[0];
    for (size_t i = 0; i < ntests; i++) {
        printf("[%02zu/%02zu] %s ... ", i + 1, ntests, tests[i].name);
        fflush(stdout);
        if (tests[i].func()) { puts("PASS"); ++passed; }
        else puts("FAIL");
    }
    printf("\n%u/%zu tests passed\n", passed, ntests);
    return passed == ntests ? 0 : 1;
}
