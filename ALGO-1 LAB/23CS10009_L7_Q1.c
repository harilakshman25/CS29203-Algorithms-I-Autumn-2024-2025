#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int startTime;
    int processTime;
    int prev_idx;   // Original index before sorting
    int isInserted;
} Task;

typedef struct {
    Task *data;
    int size;
    int capacity;
} MinHeap;

void swap(Task *a, Task *b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

void insertMinHeap(MinHeap *heap, Task task) {
    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->data = realloc(heap->data, sizeof(Task) * heap->capacity);
    }
    heap->data[heap->size] = task;
    int i = heap->size++;
    
    while (i != 0 && (heap->data[i].processTime < heap->data[(i - 1) / 2].processTime ||
            (heap->data[i].processTime == heap->data[(i - 1) / 2].processTime &&
             heap->data[i].prev_idx < heap->data[(i - 1) / 2].prev_idx))) {
        swap(&heap->data[i], &heap->data[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void minHeapify(MinHeap *heap, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < heap->size && (heap->data[left].processTime < heap->data[smallest].processTime ||
            (heap->data[left].processTime == heap->data[smallest].processTime &&
             heap->data[left].prev_idx < heap->data[smallest].prev_idx))) {
        smallest = left;
    }
    if (right < heap->size && (heap->data[right].processTime < heap->data[smallest].processTime ||
            (heap->data[right].processTime == heap->data[smallest].processTime &&
             heap->data[right].prev_idx < heap->data[smallest].prev_idx))) {
        smallest = right;
    }
    if (smallest != i) {
        swap(&heap->data[i], &heap->data[smallest]);
        minHeapify(heap, smallest);
    }
}

MinHeap *createMinHeap(int capacity) {
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
    heap->data = (Task *)malloc(sizeof(Task) * capacity);
    heap->capacity = capacity;
    heap->size = 0;
    return heap;
}

Task extractMin(MinHeap *heap) {
    Task min = heap->data[0];
    heap->data[0] = heap->data[--heap->size];
    minHeapify(heap, 0);
    return min;
}

int compare(const void *a, const void *b) {
    Task *task1 = (Task *)a;
    Task *task2 = (Task *)b;
    if (task1->startTime == task2->startTime) {
        if (task1->processTime == task2->processTime) 
            return task1->prev_idx - task2->prev_idx;
        return task1->processTime - task2->processTime;
    }
    return task1->startTime - task2->startTime;
}

int* getOrder(Task* tasks, int num_tasks, int* returnSize) {
    qsort(tasks, num_tasks, sizeof(Task), compare);

    MinHeap *heap = createMinHeap(num_tasks);
    int* result = (int*)malloc(num_tasks * sizeof(int));
    *returnSize = num_tasks;

    long long currentTime = 0;
    int taskIndex = 0;
    int resultIndex = 0;

    while (taskIndex < num_tasks || heap->size > 0) {
        if (heap->size == 0 && currentTime < tasks[taskIndex].startTime) {
            currentTime = tasks[taskIndex].startTime;
        }

        while (taskIndex < num_tasks && tasks[taskIndex].startTime <= currentTime) {
            insertMinHeap(heap, tasks[taskIndex]);
            tasks[taskIndex].isInserted = 1;
            taskIndex++;
        }

        Task nextTask = extractMin(heap);
        result[resultIndex++] = nextTask.prev_idx;
        currentTime += nextTask.processTime;
    }

    free(heap->data);
    free(heap);

    return result;
}

int main() {
    int num_tasks;

    printf("No of tasks=");
    scanf("%d", &num_tasks);

    Task tasks[num_tasks];

    printf("tasks=");
    for (int i = 0; i < num_tasks; i++) {
        scanf("%d %d", &tasks[i].startTime, &tasks[i].processTime);
        tasks[i].prev_idx = i;
        tasks[i].isInserted = 0;
    }

    int returnSize;
    int* result = getOrder(tasks, num_tasks, &returnSize);

    printf("Output=");
    for (int j = 0; j < returnSize; j++) {
        printf("%d ", result[j]);
    }
    printf("\n");

    free(result);
    return 0;
}
