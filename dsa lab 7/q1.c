#include <stdio.h>
#define MAX 100

typedef struct {
    int items[MAX];
    int front, rear;
} Queue;

void init(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isEmpty(Queue *q) {
    return q->rear < q->front;
}

int isFull(Queue *q) {
    return q->rear == MAX - 1;
}

void enqueue(Queue *q, int x) {
    if (isFull(q)) {
        printf("Queue Overflow\n");
        return;
    }
    q->items[++(q->rear)] = x;
}

void dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return;
    }
    printf("Dequeued: %d\n", q->items[(q->front)++]);
}

void peek(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Front Element: %d\n", q->items[q->front]);
}

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue: ");
    for(int i=q->front; i<=q->rear; i++)
        printf("%d ", q->items[i]);
    printf("\n");
}

int main() {
    Queue q;
    init(&q);
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    display(&q);
    peek(&q);
    dequeue(&q);
    display(&q);
    return 0;
}
