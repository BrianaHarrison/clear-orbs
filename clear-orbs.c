#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

size_t remove_orb_groups(char *orbs, size_t length) {
    int removed = 1;

    // Repeat removal until no more matching groups exist.
    while (removed) {
        removed = 0;
        size_t read = 0;
        size_t write = 0;

        while (read < length) {
            size_t start = read;

            while (read < length && orbs[read] == orbs[start]) {
                read++;
            }

            size_t group_size = read - start;

            // Remove groups containing three or more matching orbs.
            if (group_size >= 3) {
                removed = 1;
            } else {
                memmove(orbs + write, orbs + start, group_size);
                write += group_size;
            }
        }

        length = write;
        orbs[length] = '\0';
    }

    return length;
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

    // Insert the new orb at the specified position.
    memcpy(orbs, initial, position);
    orbs[position] = color;
    memcpy(orbs + position + 1, initial + position, length - position);

    length++;
    orbs[length] = '\0';

    length = remove_orb_groups(orbs, length);

    printf("%zu\n", length);

    // Free dynamically allocated memory.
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