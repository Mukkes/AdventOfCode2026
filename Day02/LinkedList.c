#include "LinkedList.h"
#define _GNU_SOURCE
#include <stdlib.h>

void CreateLinkedList(LinkedList **linkedList)
{
    void *pointer = malloc(sizeof(LinkedList));
    if (pointer == NULL)
    {
        exit(EXIT_FAILURE);
    }
    *linkedList = pointer;
    (*linkedList)->Node = NULL;
    (*linkedList)->Count = 0;
}

void DeleteLinkedList(LinkedList **linkedList)
{
    Node *current = (*linkedList)->Node;
    Node *next = NULL;
    while (current) {
        next = current->Next;
        free(current);
        current = next;
    }
    free(*linkedList);
    *linkedList = NULL;
}

Node *CreateNode(long long value)
{
    void *pointer = malloc(sizeof(Node));
    if (pointer == NULL)
    {
        exit(EXIT_FAILURE);
    }
    Node *node = (Node *)pointer;
    node->Value = value;
    node->Next = NULL;
    return node;
}

void LinkedListAdd(LinkedList *linkedList, long long value)
{
    Node **node = &(linkedList->Node);
    while ((*node)) {
        node = &((*node)->Next);
    }
    (*node) = CreateNode(value);
    linkedList->Count++;
}

void LinkedListRemove(LinkedList *linkedList, long long value)
{
    if (linkedList->Node == NULL)
    {
        exit(EXIT_FAILURE);
    }
    
    Node **node = &(linkedList->Node);
    while ((*node))
    {
        if ((*node)->Value == value)
        {
            Node *tmp = (*node)->Next;
            free(*node);
            *node = tmp;
            linkedList->Count--;
            return;
        }
        node = &((*node)->Next);
    }
    exit(EXIT_FAILURE);
}
