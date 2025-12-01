#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int move_position(int spaces, char direction, int pos);

int result = 0;

int main()
{
    FILE* input = fopen("input.txt", "r");
    if (input == NULL)
    {
        fprintf(stderr, "Cannot open input file!\n");
        return 1;
    }

    char direction;
    int spaces;
    int position = 50;

    while(fscanf(input, "%c%d\n", &direction, &spaces) != EOF)
    {
        position = move_position(spaces, direction, position);
        if (position == 0)
            result++;
    }

    printf("%d\n", result);

    return 0;
}

int move_position(int spaces, char direction, int pos)
{
    while (spaces > 99)
    {
        result++;
        spaces -= 100;
    }
        

    if (direction == 'L')
    {
        if (pos - spaces < 0)
        {
            if (pos != 0)
                result++;
            return 99 - abs(pos - spaces) + 1;
        }
            
        else
            return pos - spaces;

    } else if (direction == 'R')
    {
        if ((pos + spaces) > 99)
        {
            if (abs(99 - (pos + spaces) + 1) != 0)
                result++;
            return abs(99 - (pos + spaces) + 1);
        }
        else
            return pos + spaces;
    }
}