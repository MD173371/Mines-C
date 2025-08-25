#ifndef LINKEDLIST_H
#define LINKEDLIST_H

typedef struct Node {
    void* data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct LinkedList {
    struct Node* head;
    struct Node* tail;
    int count;
} LinkedList;

LinkedList* createLL(void);
void insertFirst(LinkedList* list, void* entry);
void insertLast(LinkedList* list, void* entry);
void* removeFirst(LinkedList* list);
void* removeLast(LinkedList* list);
void printList(LinkedList* list);
void freeLinkedList(LinkedList* list);
void* peekFirst(LinkedList* list);
void* peekLast(LinkedList* list);

#endif
