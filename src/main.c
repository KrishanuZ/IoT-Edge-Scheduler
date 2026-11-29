#include "scheduler.h"

#include <stdio.h>
#include <stdlib.h>

struct DoublyLinkedList* initialize_tasks() {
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

struct DoublyLinkedList* destroyTasks(struct DoublyLinkedList* readyQueue) {

    if (!readyQueue) {
        printf("Pointer passing has failed.\n");
        return NULL;
    }
    readyQueue = destroyList(readyQueue);
    return NULL;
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

    // 3rd line: Just the line(again)
    printf("+");
    for (size_t i = 0; i < len; i++) {
        printf("--------+"); // <space>-T-A-S-K-<space>-<number>-<dandi>: 8 characters
    }
    printf("\n");

    // 4th line: Now the ticks: Loop through all tasks
    currTask = readyQueue->head->next;
    
    unsigned int start_time = currTask->ct - currTask->bt;
    printf("%-9u", start_time);

    while (currTask != readyQueue->tail) {
        unsigned int tick = currTask->ct;
        printf("%-9u", tick);
        currTask = currTask->next;
    }
    printf("\n");
}

void run_fcfs() {
    struct DoublyLinkedList *readyQueue = initialize_tasks(); // Init the tasks

    if (!readyQueue) {
        printf("Memory Allocation for ReadyQueue has failed.\n");
        return;
    }

    if (readyQueue->length != 0) {
        // FCFS Algorithm

        printf("FCFS Algorithm:\n");
        fcfs(readyQueue);
        sortByCompletion(readyQueue); // Sorti it by completion time after applying any algo
        displayGanttChart(readyQueue); // Only display when it is NOT empty
        printf("\n");
        sortByArrival(readyQueue);
        displayList(readyQueue);
    }
    else {
        printf("Ready Queue is emoty.\n");
    }

    readyQueue = destroyList(readyQueue);
    return;
}

void run_sjf() {
    struct DoublyLinkedList *readyQueue = initialize_tasks(); // Init the tasks

    if (!readyQueue) {
        printf("Memory Allocation for ReadyQueue has failed.\n");
        return;
    }

    if (readyQueue->length != 0) {
        // SJF Algorithm
        printf("SJF Algorithm:\n");
        sjf(readyQueue);
        sortByCompletion(readyQueue); // Sorti it by completion time after applying any algo
        displayGanttChart(readyQueue); // Only display when it is NOT empty
        printf("\n");
        sortByArrival(readyQueue);
        displayList(readyQueue);
    }
    else {
        printf("Ready Queue is emoty.\n");
    }

    readyQueue = destroyList(readyQueue);
    return;
}

void run_srtf(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue) {
        printf("Memory Allocation for ReadyQueue has failed.\n");
        return;
    }
    printf("\nSRTF Algorithm:\n");
    sortByArrival(readyQueue);
    srtf(readyQueue);
    printf("\n");
    sortByCompletion(readyQueue);
    displayList(readyQueue);
    displayGanttChart(readyQueue);
}

int main() {
    printf("\nOS Scheduler and Visualizer\n\n");
    // run_fcfs();
    // printf("\n");
    // run_sjf();
    struct DoublyLinkedList *readyQueue = initialize_tasks();

    run_srtf(readyQueue);

    readyQueue = destroyTasks(readyQueue);
    return 0;
}