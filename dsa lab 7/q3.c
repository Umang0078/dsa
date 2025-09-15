#include <stdio.h>
#define MAX 5

typedef struct {
    int cq[MAX];
    int front, rear;
} CQueue;

void init(CQueue* q) {
    q->front = q->rear = -1;
}

int isEmpty(CQueue* q) {
    return q->front == -1;
}

int isFull(CQueue* q) {
    return (q->front == (q->rear + 1) % MAX);
}

void enqueue(CQueue* q, int x) {
    if (isFull(q)) {
        printf("Queue Overflow\n");
        return;
    }
    if (isEmpty(q))
        q->front = q->rear = 0;
    else
        q->rear = (q->rear + 1) % MAX;
    q->cq[q->rear] = x;
}

void dequeue(CQueue* q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return;
    }
    printf("Dequeued: %d\n", q->cq[q->front]);
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front = (q->front + 1) % MAX;
}

void display(CQueue* q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return;
    }
    int i = q->front;
    printf("Queue: ");
    while (1) {
        printf("%d ", q->cq[i]);
        if (i == q->rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

// Example main for testing
int main() {
    CQueue q;
    init(&q);
    enqueue(&q, 1); enqueue(&q, 2); enqueue(&q, 3); enqueue(&q, 4);
    display(&q);
    dequeue(&q);
    display(&q);
    enqueue(&q, 5);
    display(&q);
    return 0;
}
