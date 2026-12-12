#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"
#include <stdlib.h>

typedef struct LinkedList {
    size_t Count;
    Node *Node;
} LinkedList;

void CreateLinkedList(LinkedList **linkedList);
void DeleteLinkedList(LinkedList **linkedList);
void LinkedListAdd(LinkedList *linkedList, long long value);
void LinkedListRemove(LinkedList *linkedList, long long value);

#endif
