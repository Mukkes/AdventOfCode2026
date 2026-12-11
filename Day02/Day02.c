#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *FileName = "Input.txt";
const char Waypoints[] = { 'r', 'o', 'y', 'g', 'b', 'v', 'r', 'o', 'y', 'g', 'b', 'v' };
const size_t LengthWaypoints = sizeof(Waypoints) / sizeof(Waypoints[0]);

size_t FindIndexWaypoint(size_t start, char ch)
{
    for (size_t i = start; i < LengthWaypoints; i++)
    {
        if (Waypoints[i] == ch)
        {
            return i;
        }
    }
    exit(EXIT_FAILURE);
}

size_t CalculateDistance(char current, char next)
{
    size_t currentIndex = FindIndexWaypoint(0, current);
    size_t nextIndex = FindIndexWaypoint(currentIndex + 1, next);
    return nextIndex - currentIndex;
}

int main()
{
    FILE *filePointer = fopen(FileName, "r");
    if (filePointer == NULL)
    {
        exit(EXIT_FAILURE);
    }

    int ch;
    char current = 'r';
    unsigned long long totalDistance = 0;
    while ((ch = fgetc(filePointer)) != EOF && ch != '\n')
    {
        size_t distance = CalculateDistance(current, ch);
        totalDistance += distance;
        current = ch;
    }
    fclose(filePointer);

    printf("Part 1: %lld\n", totalDistance);

    exit(EXIT_SUCCESS);
}
