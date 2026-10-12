# Sorting

## Sorting Algorithm Used: **Insertion Sort**

### Helper function

  ```c
  void swapTask(struct SensorTask *a, struct SensorTask *b)
   ```

* **Concept**: Swaps two Tasks. Rewires the links using `leftBound` and `rightBound`.
* **Output**: No output as wiring is internal.
* **Time Complexity**: `O(1)`
* **Space Complexity**: `O(1)`

### Core Functions

1. ```c
    void sortByArrival(struct DoublyLinkedList*)
    ```

    * **Concept**: Sorts the list with respect to **Arrival Time** using **Insertion Sort** algorithm.
    * **Output**: None. Internally arranges the list in increasing order of **Arrival Time**.
    * **Time Complexity**:
      * **Best Case**: `O(N)`
      * **Average Case**: `O(N^2)`
      * **Worst Case**: `O(N^2)`
    * **Space Complexity**:
      * **Input Space**: `O(1)`
      * **Auxilary Space**: `O(1)`
      * **Output Space**: `O(1)`

2. ```c
    void sortByBurst(struct DoublyLinkedList*)
    ```

    * **Concept**: Sorts the list with respect to **Burst Time** using **Insertion Sort** algorithm.
    * **Output**: None. Internally arranges the list in increasing order of **Burst Time**.
    * **Time Complexity**:
      * **Best Case**: `O(N)`
      * **Average Case**: `O(N^2)`
      * **Worst Case**: `O(N^2)`
    * **Space Complexity**:
      * **Input Space**: `O(1)`
      * **Auxilary Space**: `O(1)`
      * **Output Space**: `O(1)`

3. ```c
    void sortByCompletion(struct DoublyLinkedList*)
    ```

    * **Concept**: Sorts the list with respect to **Completion** using **Insertion Sort** algorithm.
    * **Output**: None. Internally arranges the list in increasing order of **Completion Time**.
    * **Time Complexity**:
      * **Best Case**: `O(N)`
      * **Average Case**: `O(N^2)`
      * **Worst Case**: `O(N^2)`
    * **Space Complexity**:
      * **Input Space**: `O(1)`
      * **Auxilary Space**: `O(1)`
      * **Output Space**: `O(1)`
