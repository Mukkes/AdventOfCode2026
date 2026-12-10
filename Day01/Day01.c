#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CONTAINERSIZE 1000

typedef struct Container
{
    int Id;
    size_t Count;
} Container;

int CompareContainers(const void *a, const void *b)
{
    Container *containerA = (Container *)a;
    Container *containerB = (Container *)b;

    if (containerA->Count > containerB->Count)
    {
        return -1;
    }
    if (containerA->Count < containerB->Count)
    {
        return 1;
    }
    return 0;
}

void Add(Container *containers, size_t *count, int containerId)
{
    for (size_t i = 0; i < (*count); i++)
    {
        if (containers[i].Id == containerId)
        {
            containers[i].Count++;
            return;
        }
    }
    containers[(*count)].Id = containerId;
    containers[(*count)].Count++;
    (*count)++;
}

int main()
{
    FILE *filePointer;
    filePointer = fopen("Input.txt", "r");
    char line[5];
    size_t count = 0;
    Container containers[CONTAINERSIZE] = { 0 };
    if (filePointer != NULL)
    {
        while (fgets(line, sizeof(line), filePointer))
        {
            int id = atoi(line);
            Add(containers, &count, id);
        }
    }
    fclose(filePointer);

    qsort(containers, count, sizeof(Container), CompareContainers);

    printf("Part 1: %d\n", containers[0].Id * containers[1].Id * containers[2].Id);
    printf("Part 2: %d\n", containers[count - 1].Id * containers[count - 2].Id * containers[count - 3].Id);

    exit(EXIT_SUCCESS);
}
