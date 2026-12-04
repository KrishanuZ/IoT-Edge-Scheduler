# **IoT Edge Scheduler**

* Simulates OS CPU scheduling in C across FCFS, SJF, SRTF, and Round Robin.
* Prints per-task time metrics (`CT`, `TAT`, `WT`) and an ASCII **Gantt Chart**.
* Verified with `valgrind --leak-check=full ./run.exe`

## Data Structures Used

* **SensorTask**: Node struct allocated for each process, holding task metrics and `prev`/`next` pointers. [SensorTask](docs/01-SensorTask.md)
* **ReadyQueue**: Doubly linked list with dummy `head`/`tail` sentinels holding all `SensorTask` nodes. [ReadyQueue](docs/02-ReadyQueue.md)

## Scheduling Algorithms

* **First Come First Serve (FCFS)**: Executes processes strictly in arrival order (non-preemptive).
* **Shortest Job First (SJF)**: Picks the arrived process with the smallest burst time (non-preemptive).
* **Shortest Remaining Time First (SRTF)**: Preempts on each tick if an arrived process has a shorter remaining time.
* **Round Robin (RR)**: Runs processes for a fixed time quantum using stack-allocated `activeQueue` and `doneQueue` sentinels with `O(1)` pointer rewiring and splicing (no extra `malloc`).
* For more details: [Scheduling Algorithms](docs/04-Scheduling-Algorithms.md)

## Build & Run

Build config: [CMakeLists](CMakeLists.txt)

```bash
mkdir -p build && cd build
cmake ..
cmake --build .
./run.exe
```

## Current Limitations (`v1.0.0`)

* Tasks are hardcoded in `initialize_tasks()` inside `main.c`.
* The Gantt chart prints tasks in completion order rather than individual preemption slices for SRTF and RR.

---

## HEAP SUMMARY

![HEAP SUMMARY](images/06-Valgrind-Heap-Summary.png)

---

### **Results**

#### FCFS

![FCFS](images/02-FCFS-Output.png)

#### SJF

![SJF](images/03-SJF-Output.png)

#### SRTF

![SRTF](images/04-SRTF-Output.png)

#### RR

![RR](images/05-RR-Output.png)
