#include "scheduler.h"
#include <limits.h>

void fcfs(struct DoublyLinkedList *readyQueue) {
    if (!readyQueue || checkEmptyList(readyQueue)) {
        return;
    }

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
    size_t completed_processes = 0;
    size_t total_processes = readyQueue->length;

    if(current_tick < readyQueue->head->next->at) { // Skip to the first task
        current_tick += readyQueue->head->next->at;
    }

    // Since processes get priority by burst,
    while (completed_processes != total_processes) {
        struct SensorTask* currTask = readyQueue->head->next;
        struct SensorTask *shortestTask = NULL; // We iterate and find the task
        unsigned int min_burst_time = UINT_MAX; // Unsigned_INT MAX(Using it from <limits.h>)
        
        // Keep on iterating till tail
        while (currTask != readyQueue->tail) {
            if (currTask->at <= current_tick && currTask->ct == 0) { // If process has arrived and has not started

                if (currTask->bt < min_burst_time) {
                    min_burst_time = currTask->bt;
                    shortestTask = currTask; // Officially the current Task is now the shortest one
                }
            }
            currTask = currTask->next;
        }

        if (shortestTask != NULL) { // if there is actually a shortest Task
            current_tick += shortestTask-> bt; // Allocate process
            shortestTask->rt -= shortestTask->bt; // Preemption not allowe-ded
            shortestTask->ct = current_tick;
            shortestTask->tat = shortestTask->ct - shortestTask->at;
            shortestTask->wt = shortestTask->tat - shortestTask->bt;
            completed_processes++;
        }
        else {
            current_tick++; // Idling
        }
    }
}

void srtf(struct DoublyLinkedList *readyQueue) {
    if (!readyQueue || readyQueue->length == 0) {
        return;
    }

    unsigned int curr_tick = 0;
    size_t completed = 0;
    size_t total_processes = readyQueue->length;

    // Assumption: All processes are sorted by arrival time
    while (completed != total_processes) {

        struct SensorTask *currTask = readyQueue->head->next;
        struct SensorTask *shortest = NULL;
        unsigned int shortestTime = INT_MAX;

        // Scroll through the list to find shortest burst time at 'curr_tick'
        while (currTask != readyQueue->tail) {
            if (currTask->at <= curr_tick && currTask->rt > 0 && currTask->rt < shortestTime) {
                /*
                Conditions: 
                Arrival time <= curr tick: Task has just arrived or was waiting
                The Task has not finished(rt>0)
                Is the shortest Task
                */
                shortest = currTask;
                shortestTime = currTask->rt;
            }
            currTask = currTask->next;
        }

        if (!shortest) { // CPU idle
            curr_tick++;
            continue;
        }

        // shortest time grabbed, execute it for one tick
        curr_tick++;
        shortest->rt--;
        
        if (shortest->rt == 0) {
            completed++;
            
            // Update metrics
            shortest->ct = curr_tick;
            shortest->tat = shortest->ct - shortest->at;
            shortest->wt = shortest->tat - shortest->bt;
        }
        currTask = currTask->next;
    }
}

// Static helpers for Round-Robin
static struct SensorTask* detach_front(struct DoublyLinkedList* readyQueue) {
    if (!readyQueue || readyQueue->length == 0) {
        return NULL;
    }

    // Grab the node first
    struct SensorTask* node = readyQueue->head->next;
    // Update the new 'first' SensorTask
    readyQueue->head->next = node->next;
    node->next->prev = readyQueue->head;

    // Removing stale ptrs
    node->next = NULL;
    node->prev = NULL;

    readyQueue->length--;
    return node;
}

static void attach_back(struct DoublyLinkedList* readyQueue, struct SensorTask* node) {

    if (!node || !readyQueue || readyQueue->length == 0) {
        return;
    }

    struct SensorTask* lastNode = readyQueue->tail->prev;

    lastNode->next = node;
    node->prev = lastNode;

    node->next = readyQueue->tail;
    readyQueue->tail->prev = node;

    readyQueue->length++;
}

#define default_timeQuantum 2

void rr(struct DoublyLinkedList *readyQueue, unsigned int timeQuantum) {

    if (!readyQueue || readyQueue->length == 0) {
        return;
    }
    unsigned int tq = (timeQuantum == 0) ? default_timeQuantum : timeQuantum;

    unsigned int curr_tick = 0;
    unsigned int completed = 0;
    unsigned int total_processes = readyQueue->length;

    // Assumption: All processes are sorted wrt Arrival Time
    struct SensorTask* currTask = readyQueue->head->next;

    while (completed != total_processes) {
        
        if (curr_tick < currTask->at) { // If SensorTask has not arrived yet
            curr_tick = currTask->at;
        }

        // Only execute process if not complete
        if (currTask->rt > 0) {

            if (currTask->rt >= tq) {
                currTask->rt -= tq;
                curr_tick += tq;
            }
            else { // If timeQuantum is greater than remaining burst time
                curr_tick += currTask->rt;
                currTask->rt = 0;
            }
            
            // Update metrics as soon the process finishes
            if (currTask-> rt == 0) {
                currTask->ct = curr_tick;
                currTask->tat = currTask->ct - currTask->at;
                currTask->wt = currTask->tat - currTask->bt;
                completed++;
            }
        }
        currTask = currTask->next;

        if (currTask == readyQueue->tail) {
            currTask = readyQueue->head->next;
        }
    }
}