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

void test_sjf(struct DoublyLinkedList *readyQueue) {
    if (!readyQueue) {
        printf("Memory Allocation for ReadyQueue has failed.\n");
        return;
    }
    sjf(readyQueue);
}

void displayGanttChart(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue) {
        printf("Memory allocation for RQ has failed.\n");
        return;
    }

    struct SensorTask *currTask = readyQueue->head->next;
    size_t len = readyQueue->length;

    printf("\nCustom Gantt Chart:\n");

    // The first line: Just the line
    printf("+");
    for (size_t i = 0; i < len; i++) {
        printf("--------+"); // <space>-T-A-S-K-<space>-<number>-<dandi>: 8 characters
    }
    printf("\n");

    // The 2nd line: Task Names
    printf("|");
    while (currTask != readyQueue->tail) {
        printf (" %-6s |", currTask->taskName);
        currTask = currTask->next;
    }
    printf("\n");

    // 3rd luneL Just the line(again)
    printf("+");
    for (size_t i = 0; i < len; i++) {
        printf("--------+"); // <space>-T-A-S-K-<space>-<number>-<dandi>: 8 characters
    }
    printf("\n");

    // 4th line: Now the ticks
    currTask = readyQueue->head->next;
    
    unsigned int start_time = currTask->ct - currTask->bt;
    printf("%-9u", start_time);

    while (currTask != readyQueue->tail) {
        unsigned int tick = currTask->ct;
        printf("%-9u", tick);
        currTask = currTask->next;
    }
    printf("\n");
    
    // while (currTask != readyQueue->tail)  {// Iterate to the last
    //     unsigned int start_time = currTask-> ct - currTask->bt;

    //     printf("Task Name: [%s], Burst Time: %2u\nTick:[%2u -> %2u ]\n\n",
    //     currTask->taskName,
    //     currTask->bt,
    //     start_time,
    //     currTask->ct
    //     );
    //     currTask = currTask->next;
    // }
    // printf("\n");
}

int main() {
    struct DoublyLinkedList *readyQueue = intialize_tasks(); // Init the tasks

    if (!readyQueue) {
        return -1;
    }

    if (readyQueue->length != 0) {
        test_sjf(readyQueue);
        sortByCompletion(readyQueue); // Sorti it by completion time after applying any algo
        displayGanttChart(readyQueue); // Only display when it is NOT empty
    }
    
    readyQueue = destroyList(readyQueue);
    return 0;
}