# Structure Name: **Ready Queue**

## Underlying Concept: **DoublyLinkedList**

```c
struct DoublyLinkedList {
    struct SensorTask *head;
    struct SensorTask *tail;
    size_t length; 
};
```

* **Concept**: **head** and **tail** pointers are dynamically allocated Sentinel Nodes to eliminate `NULL` pointer edge cases.

### CORE FUNCTIONS

1. ```c
    struct DoublyLinkedList *createList()
   ```

    * **Concept**: Allocates memory to a double ended queue of type `DoublyLinkedList` consisting of structures of type `SensorTask`.(no tasks allocated)
    * **Output**: Returns a pointer to a struct of type `DoublyLinkedList`.
    * **Time Complexity**: `O(1)`
    * **Space Complexity**:
      * **Input Space**: `O(1)`
      * **Auxiliary Space**: `O(1)`
      * **Output Space**: `O(1)`

2. ```c
    bool push_front(struct DoublyLinkedList*, struct SensorTask*)
   ```

    * **Concept**: Adds a `SensorTask` at the start of the list. Increments length of the list by **1**.
    * **Output**: Returns `false` when **NULL** pointers are passed. Returns `true` upon successful insertion.
    * **Time Complexity**: `O(1)`
    * **Space Complexity**:
      * **Input Space**: `O(1)`
      * **Auxiliary Space**: `O(1)`
      * **Output Space**: `O(1)`

3. ```c
    bool push_back(struct DoublyLinkedList*, struct SensorTask*)
   ```

   * **Concept**: Adds a `SensorTask` at the end of the list. Increments length of the list by **1**.
   * **Output**: Returns `false` when **NULL** pointers are passed. Returns `true` upon successful insertion.
   * **Time Complexity**: `O(1)`
   * **Space Complexity**:
     * **Input Space**: `O(1)`
     * **Auxiliary Space**: `O(1)`
     * **Output Space**: `O(1)`

4. ```c
    struct SensorTask *pop_front(struct DoublyLinkedList*)
   ```

   * **Concept**: Removes a `SensorTask` from the start of the list. Decrements length of the list by **1**.
   * **Output**: Returns `false` when **NULL** pointers are passed. Returns `true` upon successful removal.
   * **Time Complexity**: `O(1)`
   * **Space Complexity**:
     * **Input Space**: `O(1)`
     * **Auxiliary Space**: `O(1)`
     * **Output Space**: `O(1)`

5. ```c
    struct SensorTask *pop_back(struct DoublyLinkedList*)
   ```

   * **Concept**: Removes a `SensorTask` at the end of the list. Decrements length of the list by **1**.
   * **Output**: Returns `false` when **NULL** pointers are passed. Returns `true` upon successful removal.
   * **Time Complexity**: `O(1)`
   * **Space Complexity**:
     * **Input Space**: `O(1)`
     * **Auxiliary Space**: `O(1)`
     * **Output Space**: `O(1)`

6. ```c
    struct DoublyLinkedList *destroyList(struct DoublyLinkedList*)
   ```

   * **Concept**: frees all SensorTask nodes, the dummy `head`/`tail` sentinels, and the list struct itself,preventing dangling pointers.
   * **Output**: Returns a **NULL** pointer.
   * **Time Complexity**: `O(N)`
   * **Space Complexity**:
     * **Input Space**: `O(1)`
     * **Auxiliary Space**: `O(1)`
     * **Output Space**: `O(1)`

7. ```c
    struct DoublyLinkedList *displayList(struct DoublyLinkedList*)
   ```

   * **Concept**: Traverses and displays `SensorTask`.
   * **Output**: Time metrics of each `SensorTask`.
   * **Time Complexity**: `O(N)`
   * **Space Complexity**:
     * **Input Space**: `O(1)`
     * **Auxiliary Space**: `O(1)`
     * **Output Space**: `O(1)`
