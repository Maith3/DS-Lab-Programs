//From the final vault-8
#include <stdio.h>
#include <stdlib.h>


//i)Circular Queue
typedef struct Cq
{
    int*cirq;
    int front,rear;
    int capacity;
}Cq;

void enqueue(Cq*p){
    if(p->front==(p->rear+1)%p->capacity){
        printf("Resizing circular queue...\n");
        int*newarr=(int*)realloc(p->cirq,2*p->capacity*sizeof(int));
    if(newarr==NULL){
        printf("Memory allocation failure...\n");
        return;
    }
    p->cirq=newarr;
    if(p->front>p->rear){
        for(int i=0;i<=p->rear;i++){
            p->cirq[i+p->capacity]=p->cirq[i];
        }
        p->rear+=p->capacity;
    }
    p->capacity*=2;
    }
    int val;
    printf("Enter the value to enqueue: ");
    scanf("%d",&val);
    if(p->front==-1){
        p->front++;
    }
    p->rear=(p->rear+1)%p->capacity;
    p->cirq[p->rear]=val;
}

void display(Cq*p){
    if(p->front==-1){
        printf("Queue Empty\n");
        return;
    }
    printf("QUEUE:\t");
    for(int i=p->front;i!=p->rear;i=(i+1)%p->capacity){
        printf("%d ",p->cirq[i]);
    }
    printf("%d\n",p->cirq[p->rear]);
}

void dequeue(Cq*p){
    if(p->front==-1){
        printf("Queue Underflow\n");
        return;
    }
    printf("Dequeued value: %d\n",p->cirq[p->front]);
    if(p->front==p->rear){
        p->front=p->rear=-1;
    }
    else{
        p->front=(p->front+1)%p->capacity;
    }
}

void peek(Cq*p){
    if(p->front==-1){
        printf("Queue Empty\n");
        return;
    }
    printf("First Element of Circular Queue: %d\n",p->cirq[p->front]);
}

void main(){
    int ch;
    Cq*p=(Cq*)malloc(sizeof(Cq));
    if(p==NULL){
        printf("Memory allocation failed...\n");
        return;
    }

    printf("\nEnter the initial maximum capacirty of queue: ");
    scanf("%d",&p->capacity);
    p->cirq=(int*)calloc(p->capacity,sizeof(int));
    if(p->cirq==NULL){
        printf("Memory allocation failure...\n");
        return;
    }
    p->front=p->rear=-1;

    for(;;){
        printf("\nEnter:\n1. To enqueue\n2. To display\n3. To dequeue\n4. To peek\n0. To exit\n");
        printf("Enter your choice from above: ");
        scanf("%d",&ch);
        switch(ch){
            case 1:
            enqueue(p);
            break;

            case 2:
            display(p);
            break;

            case 3:
            dequeue(p);
            break;

            case 4:
            peek(p);
            break;

            case 0:
            free(p->cirq);
            free(p);
            exit(0);

            default:
            printf("Invalid Choice! Please Enter Again...\n");

        }
    }
}
