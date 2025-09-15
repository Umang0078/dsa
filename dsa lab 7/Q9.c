#include <stdio.h>
#define MAX 100
typedef struct {
    int arr[MAX]; int front, rear;
} Queue;
void init(Queue* q){ q->front=0; q->rear=-1; }
int isEmpty(Queue* q) { return q->rear < q->front; }
void enqueue(Queue* q, int x) { if(q->rear<MAX-1) q->arr[++q->rear]=x; }
int dequeue(Queue* q) { return isEmpty(q)?-1 : q->arr[q->front++]; }

int main() {
    Queue q; init(&q);
    enqueue(&q, 101); enqueue(&q, 102); enqueue(&q, 103); // process IDs
    printf("CPU FCFS Simulation:\n");
    while (!isEmpty(&q))
        printf("Processing PID: %d\n", dequeue(&q));
    return 0;
}
