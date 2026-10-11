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
