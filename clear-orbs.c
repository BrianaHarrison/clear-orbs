
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>


size_t remove_orb_groups(char *orbs, size_t length) {
    char *stack = malloc(length + 1);
    size_t *counts = malloc((length + 1) * sizeof(size_t));

    if (stack == NULL || counts == NULL) {
        free(stack);
        free(counts);
        return length;
    }

    size_t top = 0;
    size_t i = 0;

    while (i < length) {
        size_t start = i;

        while (i < length && orbs[i] == orbs[start]) {
            i++;
        }

        size_t group_size = i - start;

        if (group_size >= 3) {
            continue;
        }

        if (top > 0 && stack[top - 1] == orbs[start]) {
            counts[top - 1] += group_size;

            if (counts[top - 1] >= 3) {
                top--;
            }
        } else {
            stack[top] = orbs[start];
            counts[top] = group_size;
            top++;
        }
    }

    size_t result_length = 0;

    for (size_t j = 0; j < top; j++) {
        for (size_t k = 0; k < counts[j]; k++) {
            orbs[result_length++] = stack[j];
        }
    }

    orbs[result_length] = '\0';

    free(stack);
    free(counts);

    return result_length;
}

int read_and_process_input_set(void) {
    char *initial = NULL;
    char *instruction = NULL;
    size_t initial_capacity = 0;
    size_t instruction_capacity = 0;

    ssize_t initial_length = getline(&initial, &initial_capacity, stdin);

    if (initial_length == -1) {
        free(initial);
        return 0;
    }

    ssize_t instruction_length =
        getline(&instruction, &instruction_capacity, stdin);

    if (instruction_length == -1) {
        free(initial);
        free(instruction);
        return 0;
    }

    size_t length = (size_t)initial_length;

    while (length > 0 &&
           (initial[length - 1] == '\n' || initial[length - 1] == '\r')) {
        length--;
    }

    initial[length] = '\0';

    int position;
    char color;

    if (sscanf(instruction, "%d %c", &position, &color) != 2 ||
        position < 0 || (size_t)position > length) {
        free(initial);
        free(instruction);
        return 0;
    }

    char *orbs = malloc(length + 2);

    if (orbs == NULL) {
        free(initial);
        free(instruction);
        return 0;
    }

    memcpy(orbs, initial, position);
    orbs[position] = color;
    memcpy(orbs + position + 1, initial + position, length - position);

    length++;
    orbs[length] = '\0';

    length = remove_orb_groups(orbs, length);

    printf("%zu\n", length);

    free(orbs);
    free(initial);
    free(instruction);

    return 1;
}

int main(void) {
    while (read_and_process_input_set()) {
    }

    return 0;
}
