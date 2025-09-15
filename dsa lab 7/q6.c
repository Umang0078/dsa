#include <stdio.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int top;
} Stack;

void init(Stack* s) { s->top = -1; }
int isEmpty(Stack* s) { return s->top == -1; }
int isFull(Stack* s) { return s->top == MAX - 1; }
void push(Stack* s, int x) {
    if (isFull(s)) { printf("Stack Overflow\n"); return; }
    s->arr[++s->top] = x;
}
int pop(Stack* s) {
    if (isEmpty(s)) { printf("Stack Underflow\n"); return -1; }
    return s->arr[(s->top)--];
}
int peek(Stack* s) {
    if (isEmpty(s)) { printf("Stack Empty\n"); return -1; }
    return s->arr[s->top];
}

// Enqueue-costly: push all to s2, push x to s1, push back to s1
typedef struct {
    Stack s1, s2;
} QueueEC;

void initEC(QueueEC* q) { init(&q->s1); init(&q->s2); }
void enqueueEC(QueueEC* q, int x) {
    while (!isEmpty(&q->s1)) push(&q->s2, pop(&q->s1));
    push(&q->s1, x);
    while (!isEmpty(&q->s2)) push(&q->s1, pop(&q->s2));
}
void dequeueEC(QueueEC* q) {
    if (isEmpty(&q->s1)) { printf("Underflow\n"); return; }
    printf("Dequeued: %d\n", pop(&q->s1));
}
void displayEC(QueueEC* q) {
    printf("Queue: ");
    for (int i = 0; i <= q->s1.top; i++)
        printf("%d ", q->s1.arr[i]);
    printf("\n");
}

// Dequeue-costly: push all from s1 to s2 only when s2 is empty
typedef struct {
    Stack s1, s2;
} QueueDC;

void initDC(QueueDC* q) { init(&q->s1); init(&q->s2); }
void enqueueDC(QueueDC* q, int x) { push(&q->s1, x); }
void dequeueDC(QueueDC* q) {
    if (isEmpty(&q->s2)) {
        while (!isEmpty(&q->s1))
            push(&q->s2, pop(&q->s1));
    }
    if (isEmpty(&q->s2)) { printf("Underflow\n"); return; }
    printf("Dequeued: %d\n", pop(&q->s2));
}
void displayDC(QueueDC* q) {
    printf("Queue: ");
    for (int i = 0; i <= q->s2.top; i++)
        printf("%d ", q->s2.arr[q->s2.top - i]);
    for (int i = 0; i <= q->s1.top; i++)
        printf("%d ", q->s1.arr[i]);
    printf("\n");
}


int main() {
    QueueEC qec; QueueDC qdc;
    initEC(&qec); initDC(&qdc);
    printf("Enqueue-costly:\n");
    enqueueEC(&qec, 10); enqueueEC(&qec, 20); enqueueEC(&qec, 30);
    displayEC(&qec);
    dequeueEC(&qec); displayEC(&qec);

    printf("Dequeue-costly:\n");
    enqueueDC(&qdc, 40); enqueueDC(&qdc, 50); enqueueDC(&qdc, 60);
    displayDC(&qdc);
    dequeueDC(&qdc); displayDC(&qdc);
    return 0;
}
