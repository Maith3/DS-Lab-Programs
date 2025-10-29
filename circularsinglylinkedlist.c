//6

#include <stdio.h>
#include <stdlib.h>

typedef struct NODE{
    int data;
    struct NODE*next;
}NODE;

NODE*create(){
    NODE*newNode=(NODE*)malloc(sizeof(NODE));
    if(newNode==NULL){
        printf("Memory allocation failed...\n");
    }
    newNode->data=0;
    newNode->next=newNode;

    return newNode;
}

void display(NODE*head){
    if(head->data==0){
        printf("LIST EMPTY\n");
        return;
    }

    NODE*temp=head->next;

    while(temp->next!=head){
        printf("%d-> ",temp->data);
        temp=temp->next;
    }
    printf("%d\n",temp->data);
}

NODE*insert_front(NODE*head){
    NODE*newNode=create();
    int val;
    printf("Enter value to insert: ");
    scanf("%d",&val);

    newNode->data=val;

    newNode->next=head->next;
    head->next=newNode;

    head->data++;

    return head;

}

NODE*insert_rear(NODE*head){
    NODE*newNode=create();
    int val;
    printf("Enter value to insert: ");
    scanf("%d",&val);

    newNode->data=val;

    NODE*temp=head->next;

    while(temp->next!=head){
        temp=temp->next;
    }
    temp->next=newNode;
    newNode->next=head;
    head->data++;
    return head;
}

NODE*delete_front(NODE*head){
    if(head->next==head){
        printf("LIST EMPTY\n");
        return head;
    }

    NODE*temp=head->next;

    head->next=temp->next;
    free(temp);
    head->data--;
    return head;
}

NODE*delete_rear(NODE*head){
    if(head->next==head){
        printf("LIST EMPTY\n");
        return head;
    }

    NODE*temp=head->next;
    NODE*prev=temp;
    while(temp->next!=head){
        prev=temp;
        temp=temp->next;
    }
    prev->next=temp->next;
    free(temp);
    head->data--;
    return head;
}

NODE*insert_pos(NODE*head){
    int pos;
    printf("Enter position to insert at: ");
    scanf("%d",&pos);
    if(pos<1 || pos>head->data+1){
        printf("Invalid Position!\n");
        return head;
    }

    int val;
    printf("Enter the value to insert: ");
    scanf("%d",&val);
    NODE*newNode=create();
    newNode->data=val;

    NODE*temp=head;
    for(int i=1;i<pos;i++){
        temp=temp->next;
    }

    newNode->next=temp->next;
    temp->next=newNode;

    head->data++;
    return head;
    
}

NODE*delete_pos(NODE*head){
    if(head->next==head){
        printf("LIST EMPTY\n");
        return head;
    }

    int pos;
    printf("Enter the position to delete: ");
    scanf("%d",&pos);

    if(pos<1 || pos>head->data){
        printf("Inavalid Position!\n");
        return head;
    }

    NODE*temp=head->next;
    NODE*prev=head;
    for(int i=1;i<pos;i++){
        prev=temp;
        temp=temp->next;
    }

    prev->next=temp->next;
    free(temp);
    head->data--;

    return head;    
}

NODE*delete_key(NODE*head){
    if(head->next==head){
        printf("LIST EMPTY\n");
        return head;
    }

    int key;
    printf("Enter the key to delete: ");
    scanf("%d",&key);

    int pos=search(head,key);

    if(pos==-1){
        printf("Key-> %d to delete is not found\n",key);
        return head;
    }
    NODE*temp=head->next;
    NODE*prev=head;
    for(int i=1;i<pos;i++){
        prev=temp;
        temp=temp->next;
    }
    prev->next=temp->next;
    free(temp);
    head->data--;

    return head;
}

int search(NODE*head,int key){
    NODE*temp=head->next;
    int pos=0;
    while(temp!=head){
        pos++;
        if(temp->data==key){
            return pos;
        }
        temp=temp->next;
    }
    return -1;
}

void search_key(NODE*head){
    if(head->next==head){
        printf("LIST EMPTY\n");
        return;
    }
    int key;
    printf("Enter the key to be searched: ");
    scanf("%d",&key);

    int stat=search(head,key);

    if(stat==-1){
        printf("Search Unsuccessful! Key-> %d to is not found!\n",key);
        return;
    }

    printf("Search Successful! Key-> %d found at position-> %d\n",key,stat);
}

NODE*orderedlist(NODE*head){
    NODE*temp=head;
    int val;
    printf("Enter the value to insert: ");
    scanf("%d",&val);

    NODE*newNode=create();
    newNode->data=val;

    while(temp->next!=head && temp->next->data<=newNode->data){
        temp=temp->next;
    }

    newNode->next=temp->next;
    temp->next=newNode;
    head->data++;
    return head;
}

NODE*reverse(NODE*head){
    if(head->next==head){
        printf("LIST IN EMPTY\n");
        return head;
    }

    NODE*prev=head;
    NODE*current=head->next;
    NODE*next=head;

    while(current!=head){
        next=current->next;
        current->next=prev;
        prev=current;
        current=next;
    }
    head->next=prev;
    printf("List Reversed...\n");
    return head;
}

NODE*copy(NODE*head){
    if(head->next==head){
        printf("LIST EMPTY\n");
        return head;
    }

    NODE*newHead=create();

    NODE*newtemp=newHead;
    NODE*temp=head->next;

    while(temp!=head){
        NODE*newNode=create();
        newNode=temp;
        newtemp->next=newNode;
        newtemp=newtemp->next;
        temp=temp->next;
        newHead->data++;
    }
    newtemp->next=newHead;
    printf("List Copied...\n");
    return newHead;

}

void main(){
    NODE*head=create();
    int ch;
    for(;;){
        printf("\nENTER:\n1. To display\n2. To insert at front\n3. To insert at rear\n4. To delete at front\n5. To delete at rear\n6. To insert by position\n7. To delete by position\n8. To delete by key\n9. To search by key\n10. To create an ordered list\n11. To reverse the list\n12. To create a copy of the list\n0. To EXIT\n");
        printf("Enter choice from above: ");
        scanf("%d",&ch);

        switch(ch){
            case 1:
            display(head);
            break;

            case 2:
            head=insert_front(head);
            break;

            case 3:
            head=insert_rear(head);
            break;

            case 4:
            head=delete_front(head);
            break;

            case 5:
            head=delete_rear(head);
            break;

            case 6:
            head=insert_pos(head);
            break;

            case 7:
            head=delete_pos(head);
            break;

            case 8:
            head=delete_key(head);
            break;

            case 9:
            search_key(head);
            break;

            case 10:
            head=orderedlist(head);
            break;

            case 11:
            head=reverse(head);
            break;

            case 12:
            head=copy(head);
            break;

            case 0:
            free(head);
            printf("Exiting..\n");
            exit(0);

            default:
            printf("Invalid Choice! Please Enter Again!\n");

        }
    }
}