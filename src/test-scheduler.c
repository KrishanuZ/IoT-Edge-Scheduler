#include "scheduler.h"

#include <stdio.h>

struct DoublyLinkedList* initializeTask() {
    struct DoublyLinkedList *readyQueue = createList();

    if (!readyQueue) { // Safety Check-1
        return NULL;
    }

    struct SensorTask *p1 = createTask(1, "Task 1", 0, 1);
    struct SensorTask *p2 = createTask(2, "Task 2", 2, 5);
    struct SensorTask *p3 = createTask(3, "Task 3", 5, 1);
    struct SensorTask *p4 = createTask(4, "Task 4", 1, 2);
    struct SensorTask *p5 = createTask(5, "Task 5", 4, 7);
    struct SensorTask *p6 = createTask(6, "Task 6", 2, 1);

    if (!p1 || !p2 || !p3 || !p4 || !p5 || !p6) {
        printf("Memory Allocation for Process has failed.\n");
        destroyList(readyQueue);
        return NULL;
    }

    push_back(readyQueue, p1);
    push_back(readyQueue, p2);
    push_back(readyQueue, p3);
    push_back(readyQueue, p4);
    push_back(readyQueue, p5);
    push_back(readyQueue, p6);

    printf("\nProcesses inserted as per original sequence:\n");
    displayList(readyQueue);

    return readyQueue;
}

void test_fcfs (struct DoublyLinkedList *readyQueue) {
    if(!readyQueue || checkEmptyList(readyQueue)) {
        return;
    }

    fcfs(readyQueue);

    displayList(readyQueue);
}

void test_sort() {
    struct DoublyLinkedList *readyQueue = createList();

    if(!readyQueue) {
        printf("Memory Allocation for ReadyQueue has failed.\n");
        return;
    }

    struct SensorTask *p1 = createTask(1, "Task 1", 0, 1);
    struct SensorTask *p2 = createTask(2, "Task 2", 2, 5);
    struct SensorTask *p3 = createTask(3, "Task 3", 5, 1);
    struct SensorTask *p4 = createTask(4, "Task 4", 1, 2);
    struct SensorTask *p5 = createTask(5, "Task 5", 4, 7);
    struct SensorTask *p6 = createTask(6, "Task 6", 2, 1);

    // Adding completion time:

    push_back(readyQueue, p1);
    push_back(readyQueue, p2);
    push_back(readyQueue, p3);
    push_back(readyQueue, p4);
    push_back(readyQueue, p5);
    push_back(readyQueue, p6);

    printf("\nProcesses inserted as per original sequence:\n");
    displayList(readyQueue);

    if (!p1 || !p2 || !p3 || !p4 || !p5 || !p6) {
        printf("Memory Allocation for Process has failed.\n");
        return;
    }

    printf("\nSorting by Arrival Time:\n");
    sortByArrival(readyQueue);
    displayList(readyQueue);

    printf("\nSorting by Burst Time:\n");
    sortByBurst(readyQueue);
    displayList(readyQueue);

    printf("\nSorting by Completion Time:\n");
    sortByCompletion(readyQueue);
    displayList(readyQueue);

    readyQueue = destroyList(readyQueue);
}

void printGanttChart(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue ||checkEmptyList(readyQueue)) {
        printf("Memory allocation for RQ has failed or is empty.\n");
        return;
    }

    struct SensorTask *currTask = readyQueue->head->next;

    printf("Gantt Chart:\n");
    while (currTask != readyQueue->tail)  {// Iterate to the last
        unsigned int start_time = currTask-> ct - currTask->bt;

        printf("[Tick %2u -> %2u] Executing %s (Burst: %2u)\n",
        start_time,
        currTask->ct,
        currTask->taskName,
        currTask->bt
        );
        currTask = currTask->next;
    }
    printf("\n");
}

int main() {
   
    struct DoublyLinkedList* readyQueue = initializeTask();
    if (!readyQueue) {
        printf ("Memory allocation for readyQueue has failed.\n");
        return;
    }
    
    // test_fcfs(readyQueue);
    test_sjf
    test_sort();

    // readyQueue = destroyList(readyQueue);
    
    return 0;
}