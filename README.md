# Scheduler

* Uses **Scheduling Algorithms** to sort different processes according to their priority.
* Outputs a textbook **Gantt Chart** to simulate the working of an OS.
* Has been checked with `valgrind--lead-check=full` to ensure no memory leaks. [Refer to:](CMakeLists.txt)

## Data Structures Used

* **SensorTask**: The **Node** allocated to each of the process. [Refer to:](01-SensorTask.md)
* **ReadyQueue**: The **LinkedList** which holds all of the SensorTask(s). [Refer to:](02-ReadyQueue.md)
