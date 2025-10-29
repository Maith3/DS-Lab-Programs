//7

#include <stdio.h>
#include <stdlib.h>

typedef struct NODE{
    int data;
    struct NODE*left;
    struct NODE*right;
}NODE;

NODE*create(){
    NODE*newNode=(NODE*)malloc(sizeof(NODE));
    if(newNode==NULL){
        printf("Memory allocation failed...\n");
        return newNode;
    }
    newNode->data=0;
    newNode->left=newNode->right=newNode;

    return newNode;
}

void display(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return;
    }
    NODE*temp=head->right;

    printf("LIST:\n");
    while(temp->right!=head){
        printf("%d-> ",temp->data);
        temp=temp->right;
    }
    printf("%d\n",temp->data);
}

NODE*insert_front(NODE*head){
    int val;
    printf("Enter the value to insert: ");
    scanf("%d",&val);

    NODE*newNode=create();
    newNode->data=val;

    newNode->right=head->right;
    newNode->right->left=newNode;
    head->right=newNode;
    newNode->left=head;

    head->data++;

    return head;
}

NODE*insert_rear(NODE*head){
    int val;
    printf("Enter value to insert: ");
    scanf("%d",&val);

    NODE*newNode=create();
    newNode->data=val;

    newNode->left=head->left;
    head->left=newNode;
    newNode->left->right=newNode;
    newNode->right=head;

    head->data++;
    return head;
}

NODE*delete_front(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return head;
    }

    NODE*temp=head->right;
    head->right=temp->right;
    temp->right->left=head;

    free(temp);
    head->data--;

    return head;
}

NODE*delete_rear(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return head;
    }

    NODE*temp=head->left;

    temp->left->right=head;
    head->left=temp->left;

    free(temp);
    head->data--;

    return head;
}

NODE*insert_pos(NODE*head){
    int pos;
    printf("Enter the position to insert at: ");
    scanf("%d",&pos);

    if(pos<1 || pos>head->data+1){
        printf("Invalid position!\n");
        return head;
    }
    int val;
    printf("Enter value to insert: ");
    scanf("%d",&val);

    NODE*newNode=create();
    newNode->data=val;

    if(head->right==head || head->left==head){
        head->right=newNode;
        newNode->left=head;
        newNode->right=head;
        head->left=newNode;

        head->data++;
        return head;
    }

    NODE*temp=head;

    for(int i=1;i<pos;i++){
        temp=temp->right; 
    }
    temp->right->left=newNode;
    newNode->right=temp->right;
    temp->right=newNode;
    newNode->left=temp;

    head->data++;
    return head;
}

NODE*delete_pos(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return head;
    }
    int pos;
    printf("Enter the position to delete: ");
    scanf("%d",&pos);

    if(pos<1 || pos>head->data){
        printf("Invalid position!\n");
        return head;
    }

    NODE*temp=head->right;
    NODE*prev=head;
    for(int i=1;i<pos;i++){
        prev=temp;
        temp=temp->right;
    }

    prev->right=temp->right;
    prev->right->left=prev;

    free(temp);
    head->data--;

    return head;
}

NODE*delete_key(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return head;
    }

    int key;
    printf("Enter the key to delete: ");
    scanf("%d",&key);

    int pos=search(head,key);

    if(pos==-1){
        printf("\nKey-> %d to delete does not exist in list\n",key);
        return head;
    }

    NODE*temp=head->right;
    NODE*prev=head;

    for(int i=1;i<pos;i++){
        prev=temp;
        temp=temp->right;
    }

    prev->right=temp->right;
    prev->right->left=prev;

    free(temp);
    head->data--;
    return head;
}

int search(NODE*head,int key){

    NODE*temp=head->right;

    int pos=0;
    while(temp!=head){
        pos++;
        if(temp->data==key){
            return pos;
        }
        temp=temp->right;
    }
    return -1;
}

void search_key(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return;
    }

    int key;
    printf("Enter they key to search: ");
    scanf("%d",&key);

    int stat=search(head,key);

    if(stat==-1){
        printf("Search Unsuccessful!\nKey -> %d not found in list...\n",key);
        return;
    }    

    printf("Search Successful!\nKey -> %d found in list at position -> %d\n",key,stat);
}

NODE*orderlist(NODE*head){
    int val;
    printf("Enter the value to insert: ");
    scanf("%d",&val);

    NODE*newNode=create();
    newNode->data=val;

    if(head->right==head || head->left==head){
        head->right=newNode;
        newNode->right=head;
        head->left=newNode;
        newNode->left=head;
        head->data++;
        return head;
    }

    if(newNode->data<head->right->data){
        newNode->right=head->right;
        head->right=newNode;
        newNode->right->left=newNode;
        newNode->left=head;
        head->data++;
        return head;
    }

    NODE*temp=head->right;

    while(temp->right!=head && temp->right->data<=newNode->data){
        temp=temp->right;
    }

    newNode->right=temp->right;
    newNode->right->left=newNode;
    newNode->left=temp;
    temp->right=newNode;
    head->data++;
    return head;
}

NODE*reverse(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return head;
    }

    NODE*current=head->right;
    NODE*next=current->right;
    NODE*prev=head;
    NODE*first=current;

    while(current!=head){
        next=current->right;
        current->right=current->left;
        current->left=next;
        prev=current;
        current=next;
    }
    head->right=prev;
    head->left=first;
    
    //printf("%d\t%d\n",head->right->data,head->left->data);
    return head;
}

NODE*copy(NODE*head){
    if(head->right==head || head->left==head){
        printf("LIST EMPTY\n");
        return head;
    }

    NODE*newHead=create();
    NODE*temp=head->right;
    NODE*newtemp=newHead;


   while(temp!=head){
        NODE*newNode=create();
        newNode->data=temp->data;
        newtemp->right=newNode;
        newNode->left=newtemp;
        newNode->right=newHead;
        if(newHead->data==0){
            newHead->right=newNode;
        }
        temp=temp->right;
        newtemp=newtemp->right;
        newHead->data++;
    }
    newHead->left=newtemp;
    printf("List Copied...\n");
    return newHead;
}

void main(){
    NODE*head=create();
    int ch;

    for(;;){
        printf("\nENTER:\n1. To display\n2. To insert at front\n3. To insert at rear\n4. To delete at front\n5. To delete at rear\n6. To insert by position\n7. To delete by position\n8. To delete by key\n9. To search by key\n10. To create an ordered list\n11. To reverse the list\n12. To copy the list\n");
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
            head=orderlist(head);
            break;

            case 11:
            head=reverse(head);
            break;

            case 12:
            head=copy(head);
            break;

            case 0:
            printf("Exiting...\n");
            free(head);
            exit(0);

            default:
            printf("Invalid Choice! Please Enter Again!\n");

        }
    }

}