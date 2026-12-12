#include "LinkedList.h"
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

char GetFurthestWaypoint(LinkedList *linkedList, char current)
{
    Node *node = linkedList->Node;
    size_t distance = 0;
    char furthest;
    while (node)
    {
        size_t d = CalculateDistance(current, node->Value);
        if (distance < d)
        {
            distance = d;
            furthest = node->Value;
        }
        if (distance == 6)
        {
            break;
        }
        node = node->Next;
    }
    return furthest;
}

int main()
{
    FILE *filePointer = fopen(FileName, "r");
    if (filePointer == NULL)
    {
        exit(EXIT_FAILURE);
    }

    int ch;
    LinkedList *linkedList;
    CreateLinkedList(&linkedList);
    while ((ch = fgetc(filePointer)) != EOF && ch != '\n')
    {
        LinkedListAdd(linkedList, ch);
    }
    fclose(filePointer);
    
    Node *node = linkedList->Node;
    char current = 'r';
    long long resultPart1 = 0;
    while (node)
    {
        resultPart1 += CalculateDistance(current, node->Value);
        current = node->Value;
        node = node->Next;
    }
    
    current = 'r';
    long long resultPart2 = 0;
    while (linkedList->Count > 0)
    {
        char furthest = GetFurthestWaypoint(linkedList, current);
        resultPart2 += CalculateDistance(current, furthest);
        LinkedListRemove(linkedList, furthest);
        current = furthest;
    }
    DeleteLinkedList(&linkedList);

    printf("Part 1: %lld\n", resultPart1);
    printf("Part 2: %lld\n", resultPart2);

    exit(EXIT_SUCCESS);
}
