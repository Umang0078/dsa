#include <stdio.h>
#define MAX 100

typedef struct {
    int data;
    int priority;
} Element;

typedef struct {
    Element arr[MAX];
    int size;
} PriorityQueue;

void init(PriorityQueue* q) {
    q->size = 0;
}

void enqueue(PriorityQueue* q, int data, int priority) {
    if (q->size == MAX) {
        printf("Queue Overflow\n");
        return;
    }
    q->arr[q->size].data = data;
    q->arr[q->size].priority = priority;
    q->size++;
}

void dequeue(PriorityQueue* q) {
    if (q->size == 0) {
        printf("Queue Underflow\n");
        return;
    }
    int idx = 0;
    for (int i = 1; i < q->size; i++) {
        if (q->arr[i].priority > q->arr[idx].priority)
            idx = i;
    }
    printf("Dequeued: data=%d with priority=%d\n", q->arr[idx].data, q->arr[idx].priority);
    // Shift elements left to fill gap
    for (int i = idx; i < q->size - 1; i++)
        q->arr[i] = q->arr[i+1];
    q->size--;
}

void peek(PriorityQueue* q) {
    if (q->size == 0) {
        printf("Queue is Empty\n");
        return;
    }
    int idx = 0;
    for (int i = 1; i < q->size; i++) {
        if (q->arr[i].priority > q->arr[idx].priority)
            idx = i;
    }
    printf("Front (highest priority): data=%d, priority=%d\n", q->arr[idx].data, q->arr[idx].priority);
}

void display(PriorityQueue* q) {
    if (q->size == 0) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue: ");
    for (int i = 0; i < q->size; i++)
        printf("[data=%d, priority=%d] ", q->arr[i].data, q->arr[i].priority);
    printf("\n");
}

// Example main
int main() {
    PriorityQueue q;
    init(&q);
    enqueue(&q, 100, 3);
    enqueue(&q, 200, 8);
    enqueue(&q, 300, 5);
    display(&q);
    peek(&q);
    dequeue(&q);
    display(&q);
    return 0;
}
