#include <stdio.h>
#define MAX 100
typedef struct { int data, priority; } Element;
typedef struct { Element arr[MAX]; int size; } PriorityQueue;
void init(PriorityQueue* q){ q->size=0; }
void enqueue(PriorityQueue* q, int data, int priority) {
    if(q->size<MAX){
        q->arr[q->size].data=data; q->arr[q->size].priority=priority; q->size++;
    }
}
void dequeue(PriorityQueue* q) {
    if(q->size==0){ printf("Empty\n"); return; }
    int idx=0;
    for(int i=1; i<q->size; i++)
        if(q->arr[i].priority>q->arr[idx].priority) idx=i;
    printf("Served: %d (Priority: %d)\n", q->arr[idx].data, q->arr[idx].priority);
    for(int i=idx;i<q->size-1;i++) q->arr[i]=q->arr[i+1];
    q->size--;
}

int main() {
    PriorityQueue q; init(&q);
    enqueue(&q, 201, 1); // normal
    enqueue(&q, 301, 2); // VIP
    enqueue(&q, 202, 1); // normal
    printf("Customer Service Simulation:\n");
    while(q.size) dequeue(&q);
    return 0;
}
