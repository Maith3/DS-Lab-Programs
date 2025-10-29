#include <stdio.h>
#include <stdlib.h>

//From the vaults of the final paper - 9

//Structure to define the binaty search tree
typedef struct bst{
    int data;
    struct bst*left;
    struct bst*right;
}bst;

int flag=0;
int isEmpty(int flag){
    if(flag==0){
        return 1;
    }
    else{
        return 0;
    }
}
bst*createNode(int val){
    bst*newNode=(bst*)malloc(sizeof(bst));
    if(newNode==NULL){
        printf("Memory alloaction failed...\n");
    }
    newNode->data=val;
    newNode->right=newNode->left=NULL;

    return newNode;
}

bst*insert(bst*root,int val){
    if(root==NULL){
        flag++;
        root=createNode(val);
        return root;
    }
    if(val<root->data){
        root->left=insert(root->left,val);
    }
    else if(val>root->data){
        root->right=insert(root->right,val);
    }
    else{
        printf("Duplicate values not valid!\n");
        return root;
    }
}

void display(bst*root,int level){
    if(isEmpty(flag)){
        printf("Tree empty\n");
        return;
    }
    if(root!=NULL){
    display(root->right,level+1);
    for(int i=0;i<level;i++){
        printf("    ");
    }
    printf("%d\n",root->data);
    display(root->left,level+1);
    }
}

void inorder(bst*root){
    if(isEmpty(flag)){
        printf("Tree empty\n");
        return;
    }

    if(root==NULL){
        return;
    }
    inorder(root->left);
    printf("%d ",root->data);
    inorder(root->right);
}

void preorder(bst*root){
    if(isEmpty(flag)){
        printf("Tree empty\n");
        return;
    }

    if(root==NULL){
        return;
    }
    printf("%d ",root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(bst*root){
    if(isEmpty(flag)){
        printf("Tree empty\n");
        return;
    }

    if(root==NULL){
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ",root->data);
}

void search(bst*root,int val,bst*parent){
    if(isEmpty(flag)){
        printf("Tree Empty\n");
        return;
    }
    if(root==NULL){
        printf("Search Unsuccessful!\nNode-> %d not found!\n",val);
        return;
    }

    if(val==root->data){
        printf("Search Successful! Node-> %d found!\n",root->data);

        //Printing child nodes
        if(root->right!=NULL){
            printf("Right Child: Node-> %d\n",root->right->data);
        }
        else{
            printf("No right child\n");
        }
        if(root->left!=NULL){
            printf("Left Child: Node-> %d\n",root->left->data);
        }
        else{
            printf("No left child\n");
        }

        //Parent node
        if(parent==NULL){
            printf("%d is the Root Node\n",root->data);
        }
        else{
            if(parent->right==root){
                printf("Node-> %d is the right child of Node-> %d\n",root->data,parent->data);
            }
            else{
                printf("Node-> %d is the left child of Node-> %d\n",root->data,parent->data);   
            }
        }
        return;
    }

    if(val<root->data){
        parent=root;
        search(root->left,val,parent);
    }
    if(val>root->data){
        parent=root;
        search(root->right,val,parent);
    }
}

int count(bst*root){
    if(isEmpty(flag)){
        printf("Tree Empty\n");
        return 0;
    }
    if(root==NULL){
        return 0;
    }
    else {
        return (1+count(root->left)+count(root->right));
    }
}

int height(bst*root){
    if(isEmpty(flag)){
        printf("Tree Empty\n");
        return 0;
    }
    if(root==NULL){
        return 0;
    }
    int left=height(root->left);
    int right=height(root->right);

    if(left>right){
        return left+1;
    }
    else{
        return right+1;
    }
}

void max(bst*root,bst*parent){
    if(isEmpty(flag)){
        printf("Tree Empty\n");
        return;
    }

    if(root->right==NULL){
        printf("Node containing the maximum value is: Node-> %d\n",root->data);
        if(parent==NULL){
            printf("Node-> %d is the root node\n",root->data);
        }
        else{
            printf("Node-> %d is the right child of Node-> %d\n",root->data,parent->data);
        }
        return;
    }
    else{
        parent=root;
        return max(root->right,parent);
    }
}

bst* min(bst*root){
    if(root->left==NULL){
        return root;
    }
    else{
        return min(root->left);
    }
}

bst* delete(bst*root,int val){
    if(isEmpty(flag)){
        printf("Tree Empty\n");
        return root;
    }

    if(root==NULL){
        printf("Key-> %d to delete not found in tree\n",val);
        return root;
    }
    if(root!=NULL){
        if(val>root->data){
            root->right=delete(root->right,val);
        }
        else if(val<root->data){
            root->left=delete(root->left,val);
        }
        else if(val==root->data){
            //Node to delete is a leaf node
            if(root->right==NULL && root->left==NULL){
                flag--;
                free(root);
                return NULL;
            }
            //Node to delete has only one child
            else if(root->right==NULL){
                bst*temp=root->left;
                flag--;
                free(root);
                return temp;
            }
            else if(root->left==NULL){
                bst*temp=root->right;
                flag--;
                free(root);
                return temp;
            }
            //Node to delete has both children
            else{
                flag--;
                bst*temp=min(root->right);
                root->data=temp->data;
                root->right=delete(root->right,temp->data);
            }
        }
    }
}

void bfs(bst*root){
    if(isEmpty(flag)){
        printf("Tree Empty\n");
        return;
    }
    if(root==NULL){
        return;
    }
    bst*q[100];
    int front=0,rear=0;
    q[rear++]=root;
    printf("Breadth First Search:\n");
    while(front<rear){
        bst*cur=q[front++];
        printf("%d ",cur->data);
        if(cur->left) q[rear++]=cur->left;
        if(cur->right) q[rear++]=cur->right;
    }
}
void main(){
    int ch,val;
    bst*root=NULL;
    for(;;){
        printf("\nENTER\n1. To insert node(Construction)\n2. To display\n3. To perform inorder traversal (DFS)\n4. To perform preorder traversal(DFS)\n5. To perform postorder traversal(DFS)\n6. To search a node\n7. To count the number of nodes\n8. To find the height\n9. To find the node with maximum value\n10. To delete\n11. To perform Breadth First Search\nEnter your choice from above: ");
        scanf("%d",&ch);

        switch(ch){
            case 1:
            printf("Enter the value to insert: ");
            scanf("%d",&val);
            root=insert(root,val);
            break;

            case 2:
            display(root,0);
            break;

            case 3:
            printf("Inorder traversal:\n");
            inorder(root);
            printf("\n");
            break;

            case 4:
            printf("Preorder traversal:\n");
            preorder(root);
            printf("\n");
            break;

            case 5:
            printf("Postorder traversal:\n");
            postorder(root);
            printf("\n");
            break;

            case 6:
            printf("Enter the value to search in tree: ");
            scanf("%d",&val);
            search(root,val,NULL);
            break;

            case 7:
            printf("The total number of nodes in the tree is: %d\n",count(root));
            break;

            case 8:
            printf("The height of the (binary search) tree is: %d\n",height(root));
            break;

            case 9:
            max(root,NULL);
            break;

            case 10:
            printf("Enter the value to delete: ");
            scanf("%d",&val);
            root=delete(root,val);
            break;

            case 11:
            bfs(root);
            break;

            case 0:
            printf("Exiting...\n");
            free(root);
            exit(0);

            default:
            printf("Invalid Choice! Please Enter Again!\n");

        }
    }
}