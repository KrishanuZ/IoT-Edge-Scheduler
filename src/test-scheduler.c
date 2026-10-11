#include "scheduler.h"

#include <stdio.h>

struct DoublyLinkedList *initialize_task() {
    struct DoublyLinkedList *readyQueue = createList();

    if (!readyQueue) {
        printf("Memory Allocation for ReadyQueue has failed.\n");
        return NULL;
    }

    struct ProcessNode *task[5];

    for(int i = 0; i < 5; i++) {
        task[i] = createTask(i + 1, "Test Task", i, i + 1);
        push_back(readyQueue, task[i]);
    }
    return readyQueue;
}

void test_fcfs (struct DoublyLinkedList *readyQueue) {
    if(!readyQueue || checkEmptyList(readyQueue)) {
        return;
    }

    fcfs(readyQueue);

    displayList(readyQueue);
}

void test_sort_arrival() {
    struct DoublyLinkedList *readyQueue = initialize_process();

    if(!readyQueue || checkEmptyList(readyQueue)) {
        return;
    }

    struct ProcessNode *p1 = createTask(1, "Task 1", 0, 1);
    struct ProcessNode *p2 = createTask(2, "Task 2", 2, 5);
    struct ProcessNode *p3 = createTask(3, "Task 3", 5, 1);
    struct ProcessNode *p4 = createTask(4, "Task 4", 1, 2);
    struct ProcessNode *p5 = createTask(5, "Task 5", 4, 7);
    struct ProcessNode *p6 = createTask(6, "Task 6", 2, 1);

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

    printf("\nSorting By Arrival Time:\n");
    sortByArrival(readyQueue);
    displayList(readyQueue);

    printf("\nSorting By Burst Time:\n");
    sortByBurst(readyQueue);
    displayList(readyQueue);

    readyQueue = destroyList(readyQueue);
}

void test_sort_burst() {
    struct DoublyLinkedList *readyQueue = initialize_process();

    if(!readyQueue || checkEmptyList(readyQueue)) {
        return;
    }

    struct ProcessNode *p1 = createTask(1, "Task 1", 0, 1);
    struct ProcessNode *p2 = createTask(2, "Task 2", 2, 5);
    struct ProcessNode *p3 = createTask(3, "Task 3", 5, 1);
    struct ProcessNode *p4 = createTask(4, "Task 4", 1, 2);
    struct ProcessNode *p5 = createTask(5, "Task 5", 4, 7);
    struct ProcessNode *p6 = createTask(6, "Task 6", 2, 1);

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

    printf("\nSorting By Arrival Time:\n");
    sortByBurst(readyQueue);
    displayList(readyQueue);

    printf("\nSorting By Burst Time:\n");
    sortByBurst(readyQueue);
    displayList(readyQueue);

    readyQueue = destroyList(readyQueue);
}

int main() {
    struct DoublyLinkedList *readyQueue = initialize_task();

    if(!readyQueue || checkEmptyList(readyQueue)) {
        return 1;
    }
    test_sort_burst();
    

    // test_fcfs(readyQueue);
    // test_sort_arrival();

    // readyQueue = destroyList(readyQueue);
    
    return 0;
}