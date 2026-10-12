#include "scheduler.h"

#include <stdio.h>
#include <stdlib.h>

struct DoublyLinkedList* intialize_tasks() {
    struct DoublyLinkedList *readyQueue = createList();

    if (!readyQueue) { // Safety Check: 1
        printf("Memory Allocation for Ready Queue has failed.\n");
        return NULL;
    }

    struct SensorTask *p1 = createTask(1, "Task 1", 0, 1);
    struct SensorTask *p2 = createTask(2, "Task 2", 2, 5);
    struct SensorTask *p3 = createTask(3, "Task 3", 5, 1);
    struct SensorTask *p4 = createTask(4, "Task 4", 1, 2);
    struct SensorTask *p5 = createTask(5, "Task 5", 4, 7);
    struct SensorTask *p6 = createTask(6, "Task 6", 2, 1);

    if (!p1 || !p2 || !p3 || !p4 || !p5 || !p6) { // Safety Check: 2
        printf("Memory Allocation for Process has failed.\n");
        destroyList(readyQueue);
        return NULL;
    }

    // Pushing processes
    push_back(readyQueue, p1);
    push_back(readyQueue, p2);
    push_back(readyQueue, p3);
    push_back(readyQueue, p4);
    push_back(readyQueue, p5);
    push_back(readyQueue, p6);

    return readyQueue;
}

int main() {
    struct DoublyLinkedList *readyQueue = intialize_tasks(); // Init the tasks

    if (!readyQueue) {
        return -1;
    }

    readyQueue = destroyList(readyQueue);
    return 0;
}