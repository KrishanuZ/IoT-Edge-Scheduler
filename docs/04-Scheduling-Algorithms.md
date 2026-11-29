# Scheduling Algorithms

1. ```c
    void fcfs(struct DoublyLinkedList *readyQueue)
    ```

    * **Concept**: First Come First Serve (FCFS) algorithm. (Priority: `Arrival Time`)
    * **Output**: None. Lines up all the `SensorTask` internally based on FCFS.
    * **Time Complexity**: `O(N)` (Iterates through all the tasks)
    * **Space Complexity**: `O(1)`

2. ```c
    void sjf(struct DoublyLinkedList *readyQueue)
    ```

    * **Concept**: Shortest Job First (SJF) algorithm. (Priority: `Burst Time`)
    * **Output**: None.
    * **Time Complexity**: `O(N^2)` (Outer loop enforces completion of all tasks, inner loop finds the shortest task)
    * **Space Complexity**: `O(1)`

3. ```c
    void srtf(struct DoublyLinkedList* readyQueue)
    ```

    * **Concept**: Shortest Remaining Time First(SRTF) algorithm, which is a preemptive version of SJF algorithm.(Priority: `Shortest Burst Time`)
    * **Output**: None.
    * **Time Complexity**: `O(T N)` [T stands for Tick] (Outer loop enforces completion of all tasks, inner loop proceeds the task tick by tick)
    * **Space Complexity**: `O(1)`

4. ```c
    void rr(struct DoublyLinkedList* readyQueue, unsigned int timeQuantum)
    ```

    * **Concept**: Round Robin(RR) algorithm, preempting at every `timeQuantum` ticks.
    * **Output**: None.(Internal Rewiring)
    * **Time Complexity**: O($\!\left(\sum \lceil \text{BT}_i / timeQuantum \rceil\right)$) [Zero linear scans]
    * **Space Complexity**: `O(1)`
