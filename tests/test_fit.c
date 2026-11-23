#include "fit.h"
#include <stdio.h>

int main(void) {
    fit_file_t* file = fit_open("tests/activity.fit");
    if (!file) {
        perror("fit_open");
        printf("Failed\n");
    } else {
        printf("Succeeded\n");
    }

    fit_error_t ret = fit_parse(file);
    printf("%d\n", ret);

    fit_close(file);
}
