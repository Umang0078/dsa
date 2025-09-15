#include <stdio.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int front, rear;
} Queue;

void qinit(Queue* q) { q->front = 0; q->rear = -1; }
int qempty(Queue* q) { return q->rear < q->front; }
void enqueue(Queue* q, int x) { if (q->rear<MAX-1) q->arr[++q->rear]=x; }
int dequeue(Queue* q) { return qempty(q) ? -1 : q->arr[q->front++]; }

typedef struct {
    Queue q1, q2;
} StackPushCostly;

void sinit(StackPushCostly* s) { qinit(&s->q1); qinit(&s->q2); }
void push(StackPushCostly* s, int x) {
    enqueue(&s->q2, x); // Enqueue x to q2
    while (!qempty(&s->q1)) enqueue(&s->q2, dequeue(&s->q1));
    // Swap q1 and q2
    Queue t = s->q1; s->q1 = s->q2; s->q2 = t;
}
void pop(StackPushCostly* s) {
    if (qempty(&s->q1)) printf("Stack Underflow\n");
    else printf("Popped: %d\n", dequeue(&s->q1));
}
void display(StackPushCostly* s) {
    if (qempty(&s->q1)) { printf("Stack Empty\n"); return; }
    printf("Stack (top->bottom): ");
    for(int i=s->q1.front;i<=s->q1.rear;i++)
        printf("%d ", s->q1.arr[i]);
    printf("\n");
}
int main() {
    StackPushCostly s; sinit(&s);
    push(&s,10); push(&s,20); push(&s,30);
    display(&s); pop(&s); display(&s);
    // Switch to pop-costly to try alternate below
    return 0;
}
