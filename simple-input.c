
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

int main(void) {
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;

    while ((length = getline(&line, &capacity, stdin)) != -1) {
        int count = 0;

        for (ssize_t i = 0; i < length; i++) {
            if (line[i] == 'r') {
                count++;
            }
        }

        printf("%d\n", count);
    }

    free(line);

    return 0;
}
