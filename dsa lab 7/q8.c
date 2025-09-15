#include <stdio.h>
#define MAX 10

typedef struct {
    int arr[MAX];
    int front1, rear1;
    int front2, rear2;
} TwoQueues;

void init(TwoQueues* q) {
    q->front1=q->rear1=-1; q->front2=q->rear2=MAX;
}
void enqueue1(TwoQueues* q, int x) {
    if (q->rear1+1 == q->rear2) { printf("Queue1 Overflow\n"); return; }
    if (q->rear1==-1) q->front1=0;
    q->arr[++q->rear1]=x;
}
void enqueue2(TwoQueues* q, int x) {
    if (q->rear2-1 == q->rear1) { printf("Queue2 Overflow\n"); return; }
    if (q->rear2==MAX) q->front2=MAX-1;
    q->arr[--q->rear2]=x;
}
void dequeue1(TwoQueues* q) {
    if (q->front1==-1 || q->front1>q->rear1) { printf("Queue1 Underflow\n"); return; }
    printf("Queue1 Dequeued: %d\n", q->arr[q->front1++]);
}
void dequeue2(TwoQueues* q) {
    if (q->front2==MAX || q->front2<q->rear2) { printf("Queue2 Underflow\n"); return; }
    printf("Queue2 Dequeued: %d\n", q->arr[q->front2--]);
}
void display(TwoQueues* q) {
    printf("Queue1: ");
    if (q->front1 == -1 || q->front1 > q->rear1) printf("Empty\n");
    else { for(int i=q->front1;i<=q->rear1;i++) printf("%d ",q->arr[i]); printf("\n"); }
    printf("Queue2: ");
    if (q->front2 == MAX || q->front2 < q->rear2) printf("Empty\n");
    else { for(int i=q->front2;i>=q->rear2;i--) printf("%d ",q->arr[i]); printf("\n"); }
}
int main() {
    TwoQueues q; init(&q);
    enqueue1(&q, 1); enqueue1(&q, 2);
    enqueue2(&q, 100); enqueue2(&q, 90);
    display(&q);
    dequeue1(&q); dequeue2(&q);
    display(&q);
    return 0;
}
