#include <stdio.h>
#define MAX 5

typedef struct {
    int arr[MAX];
    int front, rear;
} Deque;

void init(Deque* d) {
    d->front = d->rear = -1;
}

int isFull(Deque* d) {
    return ((d->front == 0 && d->rear == MAX-1) || (d->front == d->rear+1));
}

int isEmpty(Deque* d) {
    return d->front == -1;
}

void insertFront(Deque* d, int x) {
    if (isFull(d)) {
        printf("Deque Overflow\n");
        return;
    }
    if (isEmpty(d)) d->front = d->rear = 0;
    else if (d->front == 0) d->front = MAX-1;
    else d->front--;
    d->arr[d->front] = x;
}

void insertRear(Deque* d, int x) {
    if (isFull(d)) {
        printf("Deque Overflow\n");
        return;
    }
    if (isEmpty(d)) d->front = d->rear = 0;
    else if (d->rear == MAX-1) d->rear = 0;
    else d->rear++;
    d->arr[d->rear] = x;
}

void deleteFront(Deque* d) {
    if (isEmpty(d)) {
        printf("Deque Underflow\n");
        return;
    }
    printf("Deleted Front: %d\n", d->arr[d->front]);
    if (d->front == d->rear)
        d->front = d->rear = -1;
    else if (d->front == MAX-1)
        d->front = 0;
    else
        d->front++;
}

void deleteRear(Deque* d) {
    if (isEmpty(d)) {
        printf("Deque Underflow\n");
        return;
    }
    printf("Deleted Rear: %d\n", d->arr[d->rear]);
    if (d->front == d->rear)
        d->front = d->rear = -1;
    else if (d->rear == 0)
        d->rear = MAX-1;
    else
        d->rear--;
}

void display(Deque* d) {
    if (isEmpty(d)) {
        printf("Deque is Empty\n");
        return;
    }
    int i = d->front;
    printf("Deque: ");
    while (1) {
        printf("%d ", d->arr[i]);
        if (i == d->rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

// Example main for testing
int main() {
    Deque d;
    init(&d);
    insertRear(&d, 10); insertFront(&d, 20); insertRear(&d, 30);
    display(&d);
    deleteFront(&d); display(&d);
    deleteRear(&d); display(&d);
    return 0;
}
