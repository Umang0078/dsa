#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *front, *rear;
} Queue;

void init(Queue *q) {
    q->front = q->rear = NULL;
}

int isEmpty(Queue *q) {
    return q->front == NULL;
}

void enqueue(Queue *q, int x) {
    Node *temp = (Node*)malloc(sizeof(Node));
    if (!temp) {
        printf("Memory Allocation Failed\n");
        return;
    }
    temp->data = x;
    temp->next = NULL;
    if (q->rear)
        q->rear->next = temp;
    else
        q->front = temp;
    q->rear = temp;
}

void dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return;
    }
    Node *temp = q->front;
    printf("Dequeued: %d\n", temp->data);
    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(temp);
}

void peek(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Front Element: %d\n", q->front->data);
}

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue: ");
    Node *temp = q->front;
    while(temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Queue q;
    init(&q);
    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);
    display(&q);
    peek(&q);
    dequeue(&q);
    display(&q);
    return 0;
}
