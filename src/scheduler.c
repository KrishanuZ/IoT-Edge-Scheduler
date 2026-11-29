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
static struct SensorTask* detach_front(struct DoublyLinkedList* list) {
    if (!list || list->length == 0) {
        return NULL;
    }

    // Grab the node first
    struct SensorTask* node = list->head->next;
    // Update the new 'first' SensorTask
    list->head->next = node->next;
    node->next->prev = list->head;

    // Removing stale ptrs
    node->next = NULL;
    node->prev = NULL;

    list->length--;
    return node;
}

static void attach_back(struct DoublyLinkedList* list, struct SensorTask* node) {

    if (!node || !list) {
        return;
    }

    struct SensorTask* lastNode = list->tail->prev;

    lastNode->next = node;
    node->prev = lastNode;

    node->next = list->tail;
    list->tail->prev = node;

    list->length++;
}

#define default_timeQuantum 2

void rr(struct DoublyLinkedList *readyQueue, unsigned int timeQuantum) {

    if (!readyQueue || readyQueue->length == 0) {
        return;
    }
    unsigned int tq = (timeQuantum == 0) ? default_timeQuantum : timeQuantum;

    unsigned int curr_tick = 0;
   
    // Two queues, working on auxiliary space: activeQueue and doneQueue
    // Works directly on system stack: 
    /*
    Rule: Before rr() finishes, splice the chian back onto readyQueue heap sentinels
    else pointers will be pointing at dead stack mem
    */

    // activeQueue:
    struct SensorTask activeHead = {0}, activeTail = {0};
    activeHead.next = &activeTail;
    activeTail.prev = &activeHead;

    struct DoublyLinkedList activeQueue = {
        .head = &activeHead,
        .tail = &activeTail,
        .length = 0
    };

    // doneQueue
    struct SensorTask doneHead = {0}, doneTail = {0};
    doneHead.next = &doneTail;
    doneTail.prev = &doneHead;
    struct DoublyLinkedList doneQueue = {
        .head = &doneHead,
        .tail = &doneTail,
        .length = 0
    };

    // Assumption: readyQueue arrives with sorted AT

    while (readyQueue->length > 0 || activeQueue.length > 0) {
        // Detach all tasks one by one
        while (readyQueue->length > 0 && readyQueue->head->next->at <= curr_tick) {
            attach_back(&activeQueue, detach_front(readyQueue)); // Detach from RQ and attach to AQ
        }

        if (activeQueue.length == 0) { // Skip(idle) to next process, if activeQueue is empty
            curr_tick = readyQueue->head->next->at;
            continue;
        }

        struct SensorTask *curr = detach_front(&activeQueue);
        unsigned int run_time = (curr->rt >= tq) ? tq : curr->rt; // Guard when RT < tq
        curr->rt -= run_time;
        curr_tick += run_time;

        // Enqueue tasks to activeQueue after 'Time Quantum' ticks
        while (readyQueue->length > 0 && readyQueue->head->next->at <= curr_tick) {
            attach_back(&activeQueue, detach_front(readyQueue));
        }

        if (curr->rt == 0) {
            // Update metics
            curr->ct = curr_tick;
            curr->tat = curr->ct - curr->at;
            curr->wt = curr->tat - curr->bt;
            attach_back(&doneQueue, curr); // Once done goes to doneQueue(as per the name suggests)
        }
        else {
            attach_back(&activeQueue, curr); // If still left for processing, goes back to readyQueue
        }
    }

    // O(1) splice: Connecting chains of doneQueue to readyQueue
    if (doneQueue.length > 0) {
        struct SensorTask *first = doneQueue.head->next;
        struct SensorTask *last = doneQueue.tail->prev;

        // Bandage the first node
        readyQueue->head->next = first;
        first->prev = readyQueue->head;

        // Bandage the last node
        readyQueue->tail->prev = last;
        last->next = readyQueue->tail;

        readyQueue->length = doneQueue.length;
    }
}