#include <stdlib.h>
#include <stdio.h>
#include "linkedList.h"

LinkedList* createLL(void) {
    LinkedList* list;
    list = (LinkedList*)malloc(sizeof(LinkedList));
    
    list->head = NULL;
    list->tail = NULL;
    list->count = 0;

    return list;
}

void insertFirst(LinkedList* list, void* entry) {
    Node* newNode;
    newNode = (Node*)malloc(sizeof(Node));

    newNode->data = entry;
    newNode->next = NULL;
    newNode->prev = NULL;
    
    if (list->tail == NULL) {
        list->head = newNode;
        list->tail = newNode;
    }
    else {
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    }
    
    (list->count)++;
}

void insertLast(LinkedList* list, void* entry) {
    Node* newNode;
    newNode = (Node*)malloc(sizeof(Node));

    newNode->data = entry;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (list->tail == NULL) {
        list->head = newNode;
        list->tail = newNode;
    }
    else {
        newNode->prev = list->tail;
        list->tail->next = newNode;
        list->tail = newNode;
    }

    (list->count)++;
}

void* removeFirst(LinkedList* list) {
    Node* removedNode = NULL;
    void* removedData = NULL;

    if (list->head != NULL) {
        removedNode = list->head;
        removedData = removedNode->data;
        list->head = list->head->next;
        
        if (list->head == NULL) {
            list->tail = NULL;
        }
        else {
            list->head->prev = NULL;
        }
        
        free(removedNode);
        removedNode = NULL;
        
        (list->count)--;
    }

    return removedData;
}

void* removeLast(LinkedList* list) {
    Node* removedNode = NULL;
    void* removedData = NULL;

    if ((list->head != NULL)) {
        removedNode = list->tail;
        removedData = removedNode->data;
        list->tail = list->tail->prev;
        
        if (list->tail == NULL) {
            list->head = NULL;
        }
        else {
            list->tail->next = NULL;
        }


        free(removedNode);
        removedNode = NULL;
        
        (list->count)--;
    }

    return removedData;
}

void* peekFirst(LinkedList* list) {
    void* firstData = list->head->data;
    
    return firstData;
}

void* peekLast(LinkedList* list) {
    void* lastData = list->tail->data;
    
    return lastData;
}

void printList(LinkedList* list) {
    Node* cur = list->head;
    while (cur != NULL) {
        printf("%d -> ", *(int*)cur->data);
        cur = cur->next;
    }
    cur = NULL;
    printf("NULL\n");
}

void freeLinkedList(LinkedList* list)
{
    Node* curr;
    Node* temp;
    
    /* Set current node to first entry in list  */
    curr = list->head;
    temp = NULL;

    while ( curr != NULL )
    {
        /* Set temp node to the next entry  */
        temp = curr->next;

        /* Free the data of the current node and the node itself  */
        free(curr->data);
        free(curr);

        /* Set current node to temp node (next node) */
        curr = temp;
    }
    /* Set count to zero, head and tail to null, and free the list */
    list->count = 0;
    list->head = NULL;
    list->tail = NULL;
    free(list);
}
