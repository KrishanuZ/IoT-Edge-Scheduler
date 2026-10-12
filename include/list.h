#ifndef LIST_H
#define LIST_H

#include "task.h"

#include <stdlib.h>
#include <stdbool.h>

// Struct:
struct DoublyLinkedList {
    struct SensorTask *head;
    struct SensorTask *tail;

    size_t length; // To track the length of the DLL
};

// Core Functions for DLL:

// CRUD:
struct DoublyLinkedList *createList();
void displayList(struct DoublyLinkedList*);
bool push_front(struct DoublyLinkedList*, struct SensorTask*);
bool push_back(struct DoublyLinkedList*, struct SensorTask*);
struct SensorTask *pop_front(struct DoublyLinkedList*);
struct SensorTask *pop_back(struct DoublyLinkedList*);
struct DoublyLinkedList *destroyList(struct DoublyLinkedList*);

// Helper functions:
bool checkEmptyList(struct DoublyLinkedList*); // Helper function

// Used by scheduler
void swapProcess(struct SensorTask*, struct SensorTask*); // Helper function
void sortByArrival(struct DoublyLinkedList*);
void sortByBurst(struct DoublyLinkedList*);
void sortByCompletion(struct DoublyLinkedList*);

#endif