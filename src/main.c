#include "scheduler.h"

#include <stdio.h>
#include <stdlib.h>

struct DoublyLinkedList* initialize_tasks() {
    struct DoublyLinkedList *readyQueue = createList();

    if (!readyQueue) { // Safety Check: 1
        printf("Memory Allocation for Ready Queue has failed.\n");
        return NULL;
    }

    struct SensorTask *p1 = createTask(1, "Task 1", 0, 9);
    struct SensorTask *p2 = createTask(2, "Task 2", 2, 3);
    struct SensorTask *p3 = createTask(3, "Task 3", 5, 2);
    struct SensorTask *p4 = createTask(4, "Task 4", 1, 5);
    struct SensorTask *p5 = createTask(5, "Task 5", 6, 6);
    struct SensorTask *p6 = createTask(6, "Task 6", 3, 1);

    if (!p1 || !p2 || !p3 || !p4 || !p5 || !p6) { // Safety Check: 2
        printf("Memory Allocation for Process has failed.\n");
        free(p1);
        free(p2);
        free(p3);
        free(p4);
        free(p5);
        free(p6);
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

void resetTasks(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue) {
        printf("Pointer passing has failed.\n");
        return;
    }

    struct SensorTask *curr = readyQueue->head->next;
    while (curr != readyQueue->tail) {
        curr->rt = curr->bt;
        curr->ct = 0;
        curr->tat = 0;
        curr->wt = 0;
        curr = curr->next;
    }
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
        printf("Pointer passing has failed.\n");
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

void run_fcfs(struct DoublyLinkedList* readyQueue) {

    if (!readyQueue) {
        printf("Pointer passing has failed.\n");
        return;
    }

    printf("FCFS Algorithm:\n");
    fcfs(readyQueue);
}

void run_sjf(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue) {
        printf("Pointer passing has failed.\n");
        return;
    }

    printf("\nSJF Algorithm:\n");
    sjf(readyQueue);
}

void run_srtf(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue) {
        printf("Pointer passing has failed.\n");
        return;
    }

    printf("\nSRTF Algorithm:\n");
    srtf(readyQueue);
}

void run_rr(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue) {
        printf("Pointer passing has failed.\n");
        return;
    }
    unsigned int timeQuantum = 0;
    printf("Enter Time Quantum(0 for default):\n");
    if (scanf("%u", &timeQuantum) != 1) {
        printf("Invalid input. Using default time quantum(tq = 2).\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        timeQuantum = 0;
    }

    printf("\nRR Algorithm:\n");
    rr(readyQueue, timeQuantum);
}

int main() {
    printf("\nOS Scheduler:\n\n");

    struct DoublyLinkedList *readyQueue = NULL;

    do {
        printf("1. FCFS Algorithm.\n");
        printf("2. SJF Algorithm.\n");
        printf("3. SRTF Algorithm.\n");
        printf("4. RR Algorithm.\n");
        printf("0. Exit.\n");

        printf("\nEnter Choice:\n");

        unsigned int choice;
        if (scanf("%u", &choice) != 1) {
            printf("Invalid Input. Enter a number.\n");
            int c;  
            while ((c = getchar()) != '\n' && c != EOF) {} // Flushes bad input
            choice = 99; // Keeps loop alive
            continue;
        }

        printf("\n\n");

        if (choice == 0) {
            printf("Exiting the program.\n\n");
            break; // Early exit
        }

        if (choice > 4) {
            printf("Invalid Input.\n");
            continue; // Skip loop on invalid input
        }

        if (!readyQueue) {
            readyQueue = initialize_tasks();
            if (!readyQueue) {
            return 1;
            }
        }

        if (readyQueue->length == 0) {
            printf("The Queue is empty. Exiting...\n\n");
            return 0;
        }

        sortByArrival(readyQueue);

        switch(choice) {
            case 1:
                run_fcfs(readyQueue);
                break;
            
            case 2:
                run_sjf(readyQueue);
                break;
            
            case 3:
                run_srtf(readyQueue);
                break;
            
            case 4:
                run_rr(readyQueue);
                break;
        }

        sortByCompletion(readyQueue);
        printf("\n\nTime Metrics:\n");
        displayList(readyQueue);
        displayGanttChart(readyQueue);
        resetTasks(readyQueue);

    } while(true);

    if (readyQueue) {
        readyQueue = destroyTasks(readyQueue);
    }

    return 0;
}