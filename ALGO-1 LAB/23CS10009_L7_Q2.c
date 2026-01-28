#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pow;          // Power required by the machine
    int releaseTime;  // Time when the machine will be free
    int index;        // Index of the machine
} Machine;

typedef struct {
    Machine* data;
    int size;
    int capacity;
} MinHeap;

void swap(Machine* a, Machine* b) {
    Machine temp = *a;
    *a = *b;
    *b = temp;
}

MinHeap* createMinHeap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->data = (Machine*)malloc(sizeof(Machine) * capacity);
    heap->capacity = capacity;
    heap->size = 0;
    return heap;
}

void minHeapify(MinHeap* heap, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap->size && (heap->data[left].pow < heap->data[smallest].pow ||
                              (heap->data[left].pow == heap->data[smallest].pow &&
                               heap->data[left].index < heap->data[smallest].index))) {
        smallest = left;
    }
    if (right < heap->size && (heap->data[right].pow < heap->data[smallest].pow ||
                               (heap->data[right].pow == heap->data[smallest].pow &&
                                heap->data[right].index < heap->data[smallest].index))) {
        smallest = right;
    }
    if (smallest != i) {
        swap(&heap->data[i], &heap->data[smallest]);
        minHeapify(heap, smallest);
    }
}

void insertMinHeap(MinHeap* heap, Machine machine) {
    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->data = realloc(heap->data, sizeof(Machine) * heap->capacity);
    }
    heap->data[heap->size] = machine;
    int i = heap->size++;
    while (i != 0 && (heap->data[i].pow < heap->data[(i - 1) / 2].pow ||
                      (heap->data[i].pow == heap->data[(i - 1) / 2].pow &&
                       heap->data[i].index < heap->data[(i - 1) / 2].index))) {
        swap(&heap->data[i], &heap->data[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

Machine extractMin(MinHeap* heap) {
    Machine min = heap->data[0];
    heap->data[0] = heap->data[--heap->size];
    minHeapify(heap, 0);
    return min;
}

int main() {
    int num_machines, num_tasks;
    printf("Enter number of machines and tasks: ");
    scanf("%d %d", &num_machines, &num_tasks);

    int machines[num_machines];
    printf("Enter machine powers: ");
    for (int i = 0; i < num_machines; i++) {
        scanf("%d", &machines[i]);
    }

    int tasks[num_tasks];
    printf("Enter task durations: ");
    for (int j = 0; j < num_tasks; j++) {
        scanf("%d", &tasks[j]);
    }

    // Initialize min-heap with machine info
    MinHeap* heap = createMinHeap(num_machines);
    for (int k = 0; k < num_machines; k++) {
        Machine machine = {machines[k], 0, k}; // Initialize releaseTime to 0
        insertMinHeap(heap, machine);
    }

    int result[num_tasks];

    // Process each task based on time of insertion
    for (int j = 0; j < num_tasks; j++) {
        Machine freeMachine;
        Machine stack[num_machines];
        int stackSize = 0;

        // Collect all machines that are not yet available in a stack
        while (heap->size > 0 && heap->data[0].releaseTime > j) {
            freeMachine = extractMin(heap);
            stack[stackSize++] = freeMachine;
        }

        freeMachine = extractMin(heap);             // Extract the most eligible machine
        result[j] = freeMachine.index;              // Assign the machine to the task
        freeMachine.releaseTime = j + tasks[j];     // Update release time for the machine
        insertMinHeap(heap, freeMachine);           // Reinsert the machine into the heap

        // Reinsert all other machines back into the heap
        while (stackSize > 0) {
            insertMinHeap(heap, stack[--stackSize]);
        }
    }

    printf("Task to Machine Assignments:\n");
    for (int j = 0; j < num_tasks; j++) {
        printf("Task %d -> Machine %d\n", j, result[j]);
    }

    // Clean up
    free(heap->data);
    free(heap);

    return 0;
}
