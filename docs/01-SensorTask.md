# Structure Name: **SensorTask**

## Underlying Concept: **Node**

```c
struct SensorTask {
    pid_t tid;
    char taskName[32];
    unsigned int at;
    unsigned int bt;
    unsigned int ct;
    unsigned int tat;
    unsigned int wt;
    unsigned int rt;

    struct SensorTask *prev;
    struct SensorTask *next;
};
```

**Note**: Embedding a fixed-size `char taskName[32]` buffer inside the struct avoids separate heap allocations for strings—freeing the node cleans up the name automatically with no leak surface.

---

| Variable | Metric | Description |
| :--- | :--- | :--- |
| `tid` | Task ID | Unique ID assigned to a task. |
| `taskName[32]` | Task Name | Fixed-size buffer storing the task's name. |
| `at` | Arrival Time | Exact CPU tick when the process enters the scheduler. |
| `bt` | Burst Time | Total CPU ticks required for the process to finish. |
| `ct` | Completion Time | Exact CPU tick when the process finishes execution. |
| `tat` | Turnaround Time | Total ticks spent in the scheduler (`tat = ct - at`). |
| `wt` | Waiting Time | Total ticks spent waiting in the ready queue (`wt = tat - bt`). |
| `rt` | Remaining Time | CPU ticks left before the process completes. |
| `prev` | Previous Pointer | Pointer to the preceding `SensorTask` node in the list. |
| `next` | Next Pointer | Pointer to the following `SensorTask` node in the list. |

### Core Functions

#### 1. `createTask`

```c
struct SensorTask *createTask(pid_t tid, const char *taskName, unsigned int at, unsigned int bt);
```

* **Concept**: Allocates and initializes a `SensorTask` node on the heap using `malloc()`.
* **Output**: Returns a pointer to the allocated `struct SensorTask` (or `NULL` on failure).
* **Time Complexity**: `O(1)`
* **Space Complexity**:
  * **Input Space**: `O(1)`
  * **Auxiliary Space**: `O(1)`
  * **Output Space**: `O(1)`

#### 2. `destroyTask`

```c
struct SensorTask *destroyTask(struct SensorTask *task);
```

* **Concept**: Deallocates a `SensorTask` node using `free()`.
* **Output**: Explicitly returns `NULL` so the caller can prevent dangling pointers (`task = destroyTask(task);`).
* **Time Complexity**: `O(1)`
* **Space Complexity**:
  * **Input Space**: `O(1)`
  * **Auxiliary Space**: `O(1)`
  * **Output Space**: `O(1)`
  