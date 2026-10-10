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

**Note**: Using `char taskName[32]` ensures no leak involving strings.

---

| Variable | Metric | Description |
| :--- | :--- | :--- |
| `tid` | Task ID | Unique ID assigned to a task. |
| `taskName[32]` | Task Name | Stores the name of the task assigned. |
| `at` | Arrival Time | The exact CPU tick when the process enters. |
| `bt` | Burst Time | The number of CPU ticks requested by the process to complete its execution. |
| `ct` | Completion Time | The exact CPU tick when the process exits the scheduler. |
| `tat` | TurnAround Time | The number of ticks for which the process was inside the scheduler. `tat=ct-at` |
| `wt` | Waiting Time | The number of CPU ticks for which the process was scheduled and was not using the resource. `wt=tat-bt` |
| `rt` | Remaining Time | The number of ticks left for the process to execute. |

### Core Functions

1. ```c
    struct Processtask *createTask(pid_t tid, unsigned int at, unsigned int bt)
   ```

    * **Concept**: Allocates memory to a process task using `malloc()`.
    * **Output**: Returns a pointer to a struct of type `SensorTask`.
    * **Time Complexity**: `O(1)`
    * **Space Complexity**:
        * **Input Space**: `O(1)`
        * **Auxiliary Space**: `O(1)`
        * **Output Space**: `O(1)`

2. ```c
    struct SensorTask *destroyTask(struct SensorTask *task)
   ```

    * **Concept**: Deallocates the memory of a process task using `free()`.
    * **Output**: Explicitly returns `NULL` pointer.
    * **Time Complexity**: `O(1)`
    * **Space Complexity**:
        * **Input Space**: `O(1)`
        * **Auxiliary Space**: `O(1)`
        * **Output Space**: `O(1)`
