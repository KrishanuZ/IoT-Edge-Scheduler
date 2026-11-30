# Scheduler

* Uses **Scheduling Algorithms** to sort different processes according to their priority.
* Outputs a textbook **Gantt Chart** to simulate the working of an OS.
* Has been checked with `valgrind --leak-check=full ./run.exe` to ensure no memory leaks. [CMakeLists](CMakeLists.txt)

## Data Structures Used

* **SensorTask**: The **Node** allocated to each of the process. [SensorTask](docs/01-SensorTask.md)
* **ReadyQueue**: The **LinkedList** which holds all of the SensorTask(s). [ReadyQueue](docs/02-ReadyQueue.md)

## Scheduling Algorithms

* **First Come First Serve**(**FCFS**): Pushes all the processes following the FCFS algorithm.
* **Shortest Job First**(**SJF**): Pushes all the processes follwing the SJF algorithm.
* **Shortest Remaining Time First**(**SRTF**):
* For more details: [Scheduling Algorithms](docs/04-Scheduling-Algorithms.md)
