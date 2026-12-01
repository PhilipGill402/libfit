# libfit

A lightweight C library for reading and decoding Garmin FIT (Flexible and Interoperable Data Transfer) activity files.

`libfit` parses binary `.fit` files into C structures, giving applications access to activity records, session summaries, laps, events, and file metadata. It is intended as a foundation for running, cycling, and multisport data analysis.

## Features

- Reads FIT file headers and local message definitions.
- Parses **Record**, **Session**, **Lap**, **Event**, and **File ID** messages.
- Handles compressed timestamp headers, including 32-second rollover.
- Supports little-endian and big-endian message definitions.
- Decodes common FIT scalar field types and applies scaling to supported metrics.
- Tracks missing or invalid values using field-validity flags.
- Skips unsupported developer fields while preserving stream alignment.
- Validates FIT header and trailing file CRCs and rejects malformed messages.
- Provides indexed, read-only access to parsed messages through a public API.

This is **not a complete implementation of the FIT Profile**; see [Limitations](#limitations).

## Requirements

- A C11 compiler (the provided Makefile uses Clang)
- `make` and `ar`

## Build

From the project root:

```sh
make
```

This produces the static library at `lib/libfit.a`.

Clean generated files with:

```sh
make clean
```

## Example

An example can be found at `tests/example.c`

```

## Public API

Declared in `include/fit.h`:

| Function | Purpose |
| --- | --- |
| `fit_open(path)` | Open a FIT file; returns `NULL` on failure. |
| `fit_parse(file)` | Parse the file; returns a `fit_error_t` status. |
| `fit_get_file_id(file)` | Access file metadata. |
| `fit_record_count(file)` / `fit_get_record(file, index)` | Count and access records. |
| `fit_session_count(file)` / `fit_get_session(file, index)` | Count and access sessions. |
| `fit_lap_count(file)` / `fit_get_lap(file, index)` | Count and access laps. |
| `fit_event_count(file)` / `fit_get_event(file, index)` | Count and access events. |
| `fit_close(file)` | Release the file and its allocated resources. |

The `fit_file_t` handle is opaque. Getter results are pointers to **library-owned, read-only data**: do not free them. Treat those pointers as valid only while the associated file handle is alive and its parsed data remain unchanged.

### Missing measurements

FIT messages frequently omit fields or encode invalid sentinel values. Check `valid_fields` before reading an optional measurement:

```c
const fit_record_t *record = fit_get_record(file, 0);
if (record && (record->valid_fields & FIT_RECORD_HEART_RATE)) {
    printf("Heart rate: %u bpm\n", (unsigned)record->heart_rate);
}
```

Some decoded values are converted to physical units, including distance in meters, speed in meters per second, and elapsed time in seconds. Consult the corresponding public structure header for individual fields and units.

## Tests

Tests can be built using:

```sh
make test    # Build the test executable
make run     # Build and execute the test suite
```

The tests exercise message decoding, timestamp compression and rollover, endianness, message definition replacement, invalid FIT values, getter bounds, and rejection of corrupted or truncated files. The 19-case synthetic test suite was reported passing in development; other device files and future changes still require testing.

## Project layout

```text
include/       Public headers and message types
src/           FIT decoder and parser implementation
tests/         C tests and synthetic FIT fixtures
build/         Compiled object files and test executable (generated)
lib/           Static library (generated)
Makefile       Build configuration
```

## Limitations

- Supports a selected set of activity-related FIT global messages and fields, not the entire FIT Profile.
- Developer field payloads are skipped rather than interpreted.
- Not every FIT base type, array representation, or optional field is necessarily supported.
- This library focuses on parsing; higher-level workout analytics, exports, and visualization are separate future work.
- Passing synthetic tests is not a guarantee of compatibility with every FIT-producing device or file.

## Roadmap

- Expand compatibility testing using real FIT activities from different devices.
- Support additional FIT base types and developer-field interpretation.
- Build a separate analytics layer for splits, pacing, heart-rate zones, power, and timer-based statistics.

## FIT format reference

See the [Garmin FIT SDK](https://developer.garmin.com/fit/overview/) for format and profile documentation.
