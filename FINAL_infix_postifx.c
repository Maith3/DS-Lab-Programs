//From the vaults of FINAL infix to postfix 

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#define MAX 100

typedef struct st{
    int st[MAX];
    int top;
}st;

void display(char*arr){
    int i=0;
    while(arr[i]!='\0'){
        printf("%c",arr[i]);
        i++;
    }
    printf("\n");
}

void push(st*p,int ch){
    if(p->top==MAX-1){
        printf("Stack Overflow\n");
    }
    p->st[++p->top]=ch;
}

int pop(st*p){
    if(p->top==-1){
        printf("Stack Underflow");
        return -1;
    }
    int val=p->st[p->top];
    p->top--;
    return val;
}

int peek(st*p){
    if(p->top==-1){
        printf("Stack Empty");
        return 0;
    }
    return p->st[p->top];
}

void validity(st*p,char*infix){
    int i=0;
    while(infix[i]!='\0'){
        char ch=infix[i];
        switch (ch)
        {
        case '(':
        push(p,ch);
        break;

        case ')':
        if(p->top==-1){
            printf("Invalid Expression! Please enter proper expression\n");
            exit(0);
        }
        if(p->top!=-1 && peek(p)=='('){
            pop(p);
        }
        else{
            printf("Invalid Expression! Please enter proper expression\n");
            exit(0);
        }
        break;
        
        default:
        i++;
        }
        i++;
    }
    printf("Valid Expression!...\n");
}

int precedence(char ch){
    switch (ch)
    {
    case '+':
    case '-':
    return 1;

    case '*':
    case '/':
    return 2;

    case '^':
    return 3;
    
    default:
    return 0;
    }
}

void convert(char*infix,char*postfix){
    st*p=(st*)malloc(sizeof(st));
    if(p==NULL){
        printf("Memory allocation failure...\n");
        return;
    }
    p->top=-1;

    int i=0,j=0;
    while(infix[i]!='\0'){
        char ch=infix[i];
        switch(ch){
            case '(':
            push(p,ch);
            break;

            case ')':
            while(p->top!=-1 && peek(p)!='('){
                postfix[j++]=pop(p);
            }
            pop(p);
            break;

            case '+':
            case '-':
            case '*':
            case '/':
            case '^':
            if(p->top!=-1 && precedence(ch)<=precedence(peek(p))){
                while(p->top!=-1 && precedence(ch)<=precedence(peek(p))){
                    postfix[j++]=pop(p);
                }
            }
            push(p,ch);
            break;

            default:
            if(isalpha(ch)){
                postfix[j++]=ch;
            }
            else{
                printf("Invalid Expression!...\n");
                exit(0);
            }
        }
        i++;
    }
    while(p->top!=-1){
        postfix[j++]=pop(p);
    }
    postfix[j]='\0';
    printf("Conversion Completed...\n");
}

int evaluate(char*infix,char*postfix){
    st*p=(st*)malloc(sizeof(st));
    if(p==NULL){
        printf("memeory allocation failed...\n");
        return;
    }
    p->top=-1;
    int i=0,res,a,b,val;
    while(postfix[i]!='\0'){
        char ch=postfix[i];
        switch(ch){
            case '+':
            b=pop(p);
            a=pop(p);
            res=a+b;
            push(p,res);
            break;

            case '-':
            b=pop(p);
            a=pop(p);
            res=a-b;
            push(p,res);
            break;

            case '*':
            b=pop(p);
            a=pop(p);
            res=a*b;
            push(p,res);
            printf("%d\n",p->st[p->top]);
            break;

            case '/':
            b=pop(p);
            a=pop(p);
            res=a/b;
            push(p,res);
            break;

            case '^':
            b=pop(p);
            a=pop(p);
            res=pow(a,b);
            push(p,res);
            break;

            default:
            printf("Enter the integer value for '%c': ",ch);
            scanf("%d",&val);
            push(p,val);
        }
        i++;
    }
    return pop(p);
}

void main(){
    int ch;
    char infix[MAX],postfix[MAX];
    st*p=(st*)malloc(sizeof(st));
    if(p==NULL){
        printf("Memory allocation failure...\n");
        return;
    }
    p->top=-1;

    for(;;){
    printf("\nENTER:\n1. To enter the infix expression(in characterised form)\n2. To display\n3. To convert to postfix expression\n4. To evaluate the expression\n0. To exit\n");
    printf("Enter your choice from above: ");
    scanf("%d",&ch);
    switch(ch){
        case 1:
        printf("Enter the infix expression:\n");
        getchar();
        scanf("%[^\n]",infix);
        getchar();
        validity(p,infix);
        break;

        case 2:
        printf("Infix Expression:\n");
        display(infix);
        printf("Postfix Expression:\n");
        display(postfix);
        break;

        case 3:
        convert(infix,postfix);
        break;

        case 4:
        printf("Result after evaluation of postfix expression: %d\n",evaluate(infix,postfix));
        break;
    }
    }
}