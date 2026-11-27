#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"
#include "list.h"

void fcfs(struct DoublyLinkedList*);
void sjf(struct DoublyLinkedList*);
void srtf(struct DoublyLinkedList*);
void rr(struct DoublyLinkedList*, unsigned int);

#endif