//8 ii)From the final vault-priority queues

#include <stdio.h>
#include <stdlib.h>

typedef struct Priq{
    int*pri;
    int*q;
    int front,rear;
    int capacity;
}Priq;

void enqueue(Priq*p){
    if(p->rear==p->capacity-1){
        printf("Resizing...\n");
        int*newarrp=(int*)realloc(p->pri,2*p->capacity*sizeof(int));
        if(newarrp==NULL){
        printf("Memory allocation failed..\n");
        return;
        }
        int*newarrq=(int*)realloc(p->q,2*p->capacity*sizeof(int));
        if(newarrq==NULL){
        printf("Memory allocation failed..\n");
        return;
        }
        p->pri=newarrp;
        p->q=newarrq;

        p->capacity*=2;
    }
    int val,priority;
    printf("Enter the value: ");
    scanf("%d",&val);
    printf("Enter the priority: ");
    scanf("%d",&priority);

    if(p->front==-1){
        p->front=0;
        p->pri[++p->rear]=priority;
        p->q[p->rear]=val;
        return;
    }
    if(priority>=p->pri[p->rear]){
        p->pri[++p->rear]=priority;
        p->q[p->rear]=val;
        return;
    }
    else{
        int in=0;
        p->rear++;
        for(int i=p->rear;i>0;i--){
            if(p->pri[i-1]>priority){
                p->pri[i]=p->pri[i-1];
                p->q[i]=p->q[i-1];
            }
            else{
                in=i;
                break;
            }
        }
        p->pri[in]=priority;
        p->q[in]=val;
    }
}

void display(Priq*p){
    if(p->front==-1){
        printf("Queue Empty\n");
        return;
    }
    printf("\nDisplaying in format element -> respective priority\n");
    for(int i=p->front;i<p->rear;i++){
        printf("%d -> %d, ",p->q[i],p->pri[i]);
    }
    printf("%d -> %d\n",p->q[p->rear],p->pri[p->rear]);
}

void dequeue(Priq*p){
    if(p->front==-1){
        printf("Queue Underflow\n");
        return;
    }
    printf("Dequeued element -> respective priority: %d -> %d\n",p->q[p->front],p->pri[p->front]);
    if(p->front==p->rear){
        p->front=p->rear=-1;
        return;
    }
    for(int i=p->front;i<p->rear;i++){
        p->q[i]=p->q[i+1];
        p->pri[i]=p->pri[i+1];
    }
    p->rear--;
}

void peek(Priq*p){
    if(p->front==-1){
        printf("Queue Empty\n");
        return;
    }
    printf("First Element -> Respective Priority in Queue: %d - > %d\n",p->q[p->front],p->pri[p->front]);
}

void main(){
    Priq*p=(Priq*)malloc(sizeof(Priq));
    if(p==NULL){
        printf("Memory allocation failed..\n");
        return;
    }
    p->front=p->rear=-1;
    printf("\nEnter initial capacity of queue: ");
    scanf("%d",&p->capacity);

    p->pri=(int*)calloc(p->capacity,sizeof(int));
    p->q=(int*)calloc(p->capacity,sizeof(int));

    int ch;
    for(;;){
        printf("\nEnter:\n1. To enqueue\n2. To dequeue\n3. To display\n4. To peek\n0. To exit\n");
        printf("Enter choice from above: ");
        scanf("%d",&ch);

        switch(ch){
            case 1:
            enqueue(p);
            break;

            case 2:
            dequeue(p);
            break;

            case 3:
            display(p);
            break;
            
            case 4:
            peek(p);
            break;

            case 0:
            free(p->pri);
            free(p->q);
            free(p);
            printf("Exiting...\n");
            exit(0);

            default:
            printf("Invalid Choice! Please Enter Again...\n");

            
        }
    }
}