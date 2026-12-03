#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int** allocate_map(FILE* input, int* map_width, int* map_height);
void fill_map(FILE* input, int** map, const int map_width, const int map_height);
void print_map(FILE* input, int** map, const int map_width, const int map_height);
int check_straight_squares(int** map, const int map_width, const int map_height);
int check_rotated_squares(int** map, const int map_width, const int map_height);
void free_map(int** map, const int map_height);

int main()
{
    FILE* input = fopen("day_3.txt", "r");
    int map_width;
    int map_height;
    int** map = allocate_map(input, &map_width, &map_height);

    // We have to reopen file again to read it from beginning
    input = freopen("day_3.txt", "r", input);
    fill_map(input, map, map_width, map_height);

    int result_1 = check_straight_squares(map, map_width, map_height);
    printf("Part 1: %d\n", result_1);

    int result_2 = result_1 + check_rotated_squares(map, map_width, map_height);
    printf("Part 2: %d\n", result_2);

    free_map(map, map_height);
    fclose(input);
    return 0;
}

int** allocate_map(FILE* input, int* map_width, int* map_height)
{
    char input_str[1000];
    fgets(input_str, 1000, input);
    input_str[strcspn(input_str, "\r\n")] = '\0'; // Remove endline
    *map_width = strlen(input_str);
    int height = 1;
    
    while (fgets(input_str, 1000, input)) {
        height++;
    }

    *map_height = height;

    int** map = calloc(*map_height, sizeof(int*));
    for (int i = 0; i < *map_height; i++) {
        map[i] = calloc(*map_width, sizeof(int));
    }

    return map;
}

void fill_map(FILE* input, int** map, const int map_width, const int map_height)
{
    char input_str[1000];
    int row = 0;
    while (fgets(input_str, 1000, input)) {
        for (int i = 0; i < strlen(input_str); i++) {
            if (input_str[i] == '#') {
                map[row][i] = 1;
            }
        }
        row++;
    }
}

void print_map(FILE* input, int** map, const int map_width, const int map_height)
{
    for (int i = 0; i < map_height; i++) {
        for (int j = 0; j < map_width; j++) {
            printf("%d ", map[i][j]);
        }
        printf("\n");
    }
}

int check_straight_squares(int** map, const int map_width, const int map_height)
{
    int result = 0;

    for (int i = 0; i < map_height; i++) {
        for (int j = 0; j < map_width; j++) {
            if (map[i][j] == 1) {
                for (int k = j + 1; k < map_width; k++) {
                    if (map[i][k] == 1) {
                        int square_size = k - j;
                        // Check boundaries
                        if (i + square_size >= map_height) {
                            continue;
                        }

                        if (map[i + square_size][j] == 1 && map[i + square_size][k] == 1) {
                            result++;
                        }
                    }
                }
            }
        }
    }

    return result;
}

int check_rotated_squares(int** map, const int map_width, const int map_height)
{
    int result = 0;

    /*
     *  a    b
     *  #....#
     *  ......
     *  ......
     *  ......
     *  ......
     *  #....#
     *  d    c
     */

    for (int row_a = 0; row_a < map_height; row_a++) {
        for (int col_a = 0; col_a < map_width; col_a++) {
            // If we are in first column or last row, there cannot be rotated square, 
            // because it will go behind the borders, so we can skip it
            if (col_a == 0) {
                continue;
            }
            if (col_a == map_width - 1 || row_a == map_height - 1) {
                break;
            }

            if (map[row_a][col_a] == 1) {
                // Search in lower portion of map for trees
                for (int col_b = col_a+1; col_b < map_width; col_b++) {
                    for (int row_b = row_a+1; row_b < map_height; row_b++) {
                        if (map[row_b][col_b] == 1) {
                            // Check bounds
                            if (row_b + (col_b - col_a) >= map_height || row_a + (col_b - col_a) >= map_height) {
                                continue;
                            }
                            if (col_b - (row_b - row_a) >= map_width || col_a - (row_b - row_a) >= map_width || col_b - (row_b - row_a) < 0 || col_a - (row_b - row_a) < 0) {
                                continue;
                            }

                            // Check corresponding coordinates
                            if (map[row_b + (col_b - col_a)][col_b - (row_b - row_a)] == 1 && 
                                map[row_a + (col_b - col_a)][col_a - (row_b - row_a)] == 1) {
                                    result++;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}

void free_map(int** map, const int map_height)
{
    for (int i = 0; i < map_height; i++) {
        free(map[i]);
    }

    free(map);
}