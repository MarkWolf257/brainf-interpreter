#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define DATA_SIZE 1
#define STACK_SIZE 1

int main(const int argc, const char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "USAGE: brainf [filename]\n");
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *program_file = fopen(filename, "r");
    if (!program_file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return EXIT_FAILURE;
    }

    uint8_t *data = calloc(DATA_SIZE, sizeof(uint8_t));
    uint8_t *data_ptr = data;
    size_t data_size = DATA_SIZE;
    long *stack = calloc(STACK_SIZE, sizeof(long));
    long *stack_ptr = stack - 1;
    size_t stack_size = STACK_SIZE;

    char curr_char;

    while ((curr_char = (char) getc(program_file)) != EOF) {
        switch (curr_char) {
            case '>':
                data_ptr++;
                break;
            case '<':
                if (data_ptr > data) {
                    data_ptr--;
                }
                break;
            case '+':
                (*data_ptr)++;
                break;
            case '-':
                (*data_ptr)--;
                break;
            case '.':
                putchar(*data_ptr);
                break;
            case ',':
                *data_ptr = getchar();
                break;
            case '[':
                if (*data_ptr == 0) {
                    size_t nesting = 1;
                    while (nesting > 0) {
                        curr_char = getc(program_file);
                        if (curr_char == '[') {
                            nesting++;
                        } else if (curr_char == ']') {
                            nesting--;
                        }
                    }
                } else {
                    *(++stack_ptr) = ftell(program_file);
                }
                break;
            case ']':
                if (*data_ptr != 0) {
                    fseek(program_file, *(stack_ptr), SEEK_SET);
                } else {
                    stack_ptr--;
                }
                break;
            default:
                break;
        }

        if (data_ptr - data == data_size) {
            uint8_t *new_data = realloc(data, data_size * 2);
            if (new_data) {
                data_ptr = new_data + (data_ptr - data);
                data = new_data;
                data_size = data_size * 2;
                memset(data_ptr, 0, data_size / 2);
            }
        }

        if (stack_ptr - stack == stack_size - 1) {
            long *new_stack = realloc(stack, stack_size * 2);
            if (new_stack) {
                stack_ptr = new_stack + (stack_ptr - stack);
                stack = new_stack;
                stack_size = stack_size * 2;
                memset(stack_ptr + 1, 0, stack_size / 2);
            }
        }
    }

    fclose(program_file);
    program_file = NULL;
    free(data);
    data = NULL;
    free(stack);
    stack = NULL;

    return EXIT_SUCCESS;
}