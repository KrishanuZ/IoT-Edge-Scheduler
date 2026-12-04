# **SCHEDULING ALGORITHMS**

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
    * **Note**: Default `timeQuantum` is set to **2**.

## Elaboration on `rr()`

* **Round-Robin** function uses two static helper functions:

 ```c
 static struct SensorTask* detach_front(struct DoublyLinkedList* list)
 ```

* **Concept**: Detaches the first node.
* **Output**: `struct SensorTask*`
* **Time Complexity**: `O(1)` (Pointer Rewiring)
* **Space Complexity**:
  * **Input Space**: `O(1)`
  * **Auxiliary Space**: `O(1)`
  * **Output Space**: `O(1)`

 ```c
static void attach_back(struct DoublyLinkedList* list, struct SensorTask* node)
 ```

* **Concept**: Attaches the node at the end of the list.
* **Output**: None.
* **Time Complexity**: `O(1)` (Pointer rewiring)
* **Space Complexity**:
  * **Input Space**: `O(1)`
  * **Auxiliary Space**: `O(1)`
  * **Output Space**: `O(1)`

---

* Two queues directly allocated on system stack: `activeQueue` and `doneQueue`, saving expensive memory allocations on heap.
* Using `detach_front()` and `attach_back()` leads to `O(1)` pointer re-wiring instead of linear scans.
* Using `doneQueue` at the end to splice it back to `readyQueue`(the original pointer) in `O(1)` time.
* Zero failure. Using `malloc()` (via `createList()`) can fail and return `NULL`. If one of the queues fail, rollback code has to be written for cleanup.
* Dummy queues live in the active stack frame and are reclaimed when `rr()` finishes.
* Using `static` functions, **gcc** compiler can directly inline them at the call site, without the linker throwing an error.

## Elaboration on `rr()`

* **Round-Robin** function uses two static helper functions:

 ```c
 static struct SensorTask* detach_front(struct DoublyLinkedList* list)
 ```

* **Concept**: Detaches the first node.
* **Output**: `struct SensorTask*`
* **Time Complexity**: `O(1)` (Pointer Rewiring)
* **Space Complexity**:
  * **Input Space**: `O(1)`
  * **Auxiliary Space**: `O(1)`
  * **Output Space**: `O(1)`

 ```c
static void attach_back(struct DoublyLinkedList* list, struct SensorTask* node)
 ```

* **Concept**: Attaches the node at the end of the list.
* **Output**: None.
* **Time Complexity**: `O(1)` (Pointer rewiring)
* **Space Complexity**:
  * **Input Space**: `O(1)`
  * **Auxiliary Space**: `O(1)`
  * **Output Space**: `O(1)`

---

* Two queues directly allocated on system stack: `activeQueue` and `doneQueue`, saving expensive memory allocations on heap.
* Using `detach_front()` and `attach_back()` leads to `O(1)` pointer re-wiring instead of linear scans.
* Using `doneQueue` at the end to splice it back to `readyQueue`(the original pointer) in `O(1)` time.
* Zero failure. Using `malloc()`(via `createList()`) can fail and return `NULL`. If one of the queue fails, rollback code has to be written for cleanup.
* Dummy queues live in the active stack frame and are reclaimed when `rr()` finishes.
* Using `static` functions, **gcc** compiler can directly inline them at the top of the call, withoout the linker throwing an error.
