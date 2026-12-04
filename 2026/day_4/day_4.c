#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void read_input(FILE* input, int* result_1, int* result_2);
int shortest_sequence(const char* barcode);

int main()
{
    FILE* input = fopen("day_4.txt", "r");
    int result_1 = 0;
    int result_2 = 0;
    read_input(input, &result_1, &result_2);

    printf("Part 1: %d\n", result_1);
    printf("Part 2: %d\n", result_2);

    fclose(input);
    return 0;
}

void read_input(FILE* input, int* result_1, int* result_2)
{
    // In first iteration, calculate each row separately and count all chars
    char input_str[100];
    int complete_len = 0;
    while (fgets(input_str, 100, input)) {
        input_str[strcspn(input_str, "\r\n")] = '\0'; // Remove endline
        *result_1 += shortest_sequence(input_str);
        complete_len += strlen(input_str);
    }

    // Reopen file and make second iteration to construct one giant barcode
    input = freopen("day_4.txt", "r", input);

    char* giant_barcode = calloc(complete_len + 1, sizeof(char));
    int idx = 0;
    while (fgets(input_str, 100, input)) {
        input_str[strcspn(input_str, "\r\n")] = '\0'; // Remove endline
        strncpy(giant_barcode + idx, input_str, strlen(input_str));
        idx += strlen(input_str);
    }

    // Wait a few seconds for brute-force solution above long barcode :)
    *result_2 = shortest_sequence(giant_barcode);

    free(giant_barcode);
}

int shortest_sequence(const char* barcode)
{
    int barcode_len = strlen(barcode);

    // First, check if whole line is only '?'
    int only_unknown = 1;
    for (int i = 0; i < barcode_len; i++) {
        if (barcode[i] != '?') {
            only_unknown = 0;
            break;
        }
    }

    if (only_unknown) {
        return 1;
    }

    // Try all possible sequences, starting from shortest
    for (int i = 0; i < barcode_len; i++) {
        char* current_sequence = calloc(i+2, sizeof(char));
        int sequence_len = i+1;
        strncpy(current_sequence, barcode, sequence_len);
        
        // Go through each character in sequence and try to substitute it with
        // character that is following further in string if char is '?'
        for (int j = 0; j <= i; j++) {
            if (current_sequence[j] == '?') {
                int seek = j;

                do {
                    if (seek + sequence_len >= barcode_len) {
                        break;
                    }
                    seek += sequence_len;
                } while (barcode[seek] == '?');

                current_sequence[j] = barcode[seek];
            }

            // Check if sequence can be applied for whole line
            int correct = 1;
            for (int j = 0; j < barcode_len; j++) {
                if (barcode[j] != current_sequence[j % sequence_len] && barcode[j] != '?') {
                    correct = 0;
                    break;
                }
            }

            if (correct) {
                free(current_sequence);
                return sequence_len;
            }
        }
        free(current_sequence);
    }

    return 0;
}