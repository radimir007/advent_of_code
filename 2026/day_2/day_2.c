#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() 
{
    FILE* input = fopen("day_2.txt", "r");

    char program[10000];
    fgets(program, 10000, input);

    const char* key = "roygbv";
    int index = 0;
    int result = 0;

    for (size_t i = 0; i < strlen(program); i++) {
        do {
            index = (index + 1) % 6; // Stay within boundaries
            result++;
        } while (key[index] != program[i]);
    }

    printf("Part 1: %d\n", result);

    /*
     *  Assuming we have 6 letters - most of the moves have to take 6 steps
     *  to the same letter. But we have to subtract interfaces between different
     *  letters. That doesn't take 6, but only 5 steps. So all we need is to 
     *  subtract 1 step from each of the 5 letter interfaces.
     */
    printf("Part 2: %zu\n", strlen(program) * 6 - 5);

    fclose(input);
    return 0;
}