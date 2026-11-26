#include "fit.h"
#include <stdio.h>

int main(void) {
    fit_file_t* file = fit_open("tests/activity.fit");
    if (!file) {
        perror("fit_open");
        printf("Opening Failed\n");
    } else {
        printf("Opening Succeeded\n");
    }

    fit_error_t ret = fit_parse(file);
    if (ret != FIT_OK)
        printf("Parsing Failed\n");
    else
        printf("Parsing Succeeded\n");
    
    printf("%zu\n", fit_record_count(file));
    printf("%zu\n", fit_session_count(file));
    for (size_t i = 0; i < fit_session_count(file); ++i) {
        const fit_session_t* session = fit_get_session(file, i);
        
        if (session->valid_fields & FIT_SESSION_TOTAL_DISTANCE)
            printf("%f\n", session->total_distance);
    }



    fit_close(file);
}
