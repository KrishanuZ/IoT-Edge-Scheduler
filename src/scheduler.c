#include "scheduler.h"

void fcfs(struct DoublyLinkedList *readyQueue) {
    if (!readyQueue || checkEmptyList(readyQueue)) {
        return;
    }

    // Assumption: Processes are already sorted according to Arrival Time
    unsigned int current_tick = 0;

    struct SensorTask *currTask = readyQueue->head->next;

    while (currTask != readyQueue->tail) {
        if(current_tick < currTask->at) {
            current_tick += currTask->at;
        }

        current_tick = current_tick + currTask->bt; // Complete the Process
        currTask->ct = current_tick; // Update current tick

        // Update time netrics
        currTask->tat = currTask->ct - currTask->at; 
        currTask->wt = currTask->tat - currTask->bt;

        // Traverse to next node
        currTask = currTask->next;
    }
}

void sjf(struct DoublyLinkedList *readyQueue) {
    if (!readyQueue || checkEmptyList(readyQueue)) { // Undefined vehavior/ Empty List
        return;
    }

    // Assumption: Processes are already sorted according to Arrival Time
    unsigned int current_tick = 0;

    if(current_tick < readyQueue->head->next->at) { // Skip to the first task
        current_tick += readyQueue->head->next->at;
    }

    
}