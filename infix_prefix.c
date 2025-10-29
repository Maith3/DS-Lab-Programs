//9 b)
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#define MAX 100

typedef struct stk{
    int st[MAX];
    int top;
}stk;

void display(char*arr){
    int i=0;
    while(arr[i]!='\0'){
        printf("%c",arr[i]);
        i++;
    }
}

void push(stk*p,int ch){
    if(p->top==MAX-1){
        printf("Stack Overflow\n");
        return;
    }
    p->st[++p->top]=ch;
}

int pop(stk*p){
    if(p->top==-1){
        printf("Stack Underflow\n");
        return '\0';
    }
    int ch=p->st[p->top];
    p->top--;
    return ch;
}

int peek(stk*p){
    if(p->top==-1){
        printf("Stack Empty\n");
        return '\0';
    }

    int ch=p->st[p->top];
    return ch;
}

void clear(stk*p,char*arr){
    p->top=-1;
    memset(arr,'\0',strlen(arr));
}

void validity(char*infix,stk*p){
    int i=0;
    while(infix[i]!='\0'){
        char ch=infix[i];

        switch(ch){
            case '(':
            push(p,ch);
            break;

            case ')':
            if(p->top==-1){
                printf("Invalid Expression!...\n");
                clear(p,infix);
                return;
            }

            else if(peek(p)=='('){
                pop(p);
            }

            else{
                printf("Invalid expression!..\n");
                clear(p,infix);
                return;
            }
            break;

            default:
            i++;
        }
        i++;
    }
    printf("Valid expression!...\n");
}

void reverse(char*arr){
    int n=strlen(arr);
    for(int i=0;i<n/2;i++){
        char temp=arr[i];
        arr[i]=arr[n-i-1];
        arr[n-1-i]=temp;
    }
}

int precedence(char ch){
    switch(ch){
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

void conversion(char*infix,char*prefix){
    char temp[MAX]={0};
    strcpy(temp,infix);
    reverse(temp);

    stk*p=(stk*)malloc(sizeof(stk));
    if(p==NULL){
        printf("Memory Allocation failed...\n");
        return;
    }
    p->top=-1;
    int i=0,j=0;
    while(temp[i]!='\0'){
        char ch=temp[i];

        switch(ch){
            case ')':
            push(p,ch);
            break;

            case '(':
            while(p->top!=-1 && peek(p)!=')'){
                prefix[j++]=pop(p);
            }
            pop(p);
            break;

            case '+':
            case '-':
            case '*':
            case '/':
            case '^':
            if(p->top!=-1 && precedence(ch)>=precedence(peek(p))){
                push(p,ch);
            }
            else{
                while(p->top!=-1 && precedence(peek(p))>precedence(ch)){
                prefix[j++]=pop(p);
                }
                push(p,ch);
            }
            break;

            default:
            if(isalpha(ch)){
            prefix[j++]=ch;
            }
            else{
                printf("Invalid character in expression!..\n");
                clear(p,infix);
                clear(p,prefix);
            }
        }
        i++;
    }

    while(p->top!=-1){
        prefix[j++]=pop(p);
    }
    prefix[j]='\0';
    reverse(prefix);
}

int evaluate(char*prefix){
    stk*p=(stk*)malloc(sizeof(stk));
    if(p==NULL){
        printf("Memory allocation failed...\n");
        return 0;
    }
    p->top=-1;
    reverse(prefix);

    int i=0;
    int a,b,res;
    int val;
    while(prefix[i]!='\0'){
        char ch=prefix[i];
        switch(ch){
            case '+':
            a=pop(p);
            b=pop(p);
            res=a+b;
            push(p,res);
            break;

            case '-':
            a=pop(p);
            b=pop(p);
            res=a-b;
            push(p,res);
            break;

            case '*':
            a=pop(p);
            b=pop(p);
            res=a*b;
            push(p,res);
            break;

            case '/':
            a=pop(p);
            b=pop(p);
            res=a/b;
            push(p,res);
            break;

            case '^':
            a=pop(p);
            b=pop(p);
            res=pow(a,b);
            push(p,res);
            break;
            
            default:
            printf("Enter the value for character '%c': ",ch);
            scanf("%d",&val);
            push(p,val);
        }
        i++;
}
return pop(p);
}

void main(){
    int ch;
    stk*p=(stk*)malloc(sizeof(stk));
    if(p==NULL){
        printf("Memory allocation failure...\n");
        return;
    }
    p->top=-1;

    char infix[MAX],prefix[MAX]={0};
    for(;;){
        printf("\nENTER:\n1. To enter the infix expression\n2. To convert to prefix\n3. To display expressions\n4. To evaluate\n0. To exit\nEnter your choice from above: ");
        scanf("%d",&ch);

        switch(ch){
            case 1:
            printf("Enter the infix expression(in characterisation form):\n");
            getchar();
            scanf("%[^\n]",infix);
            validity(infix,p);
            break;

            case 2:
            conversion(infix,prefix);
            printf("Conversion Completed...\n");
            break;

            case 3:
            printf("Infix Expression:\n");
            display(infix);
            printf("\nPrefix Expression:\n");
            display(prefix);
            break;

            case 4:
            printf("Result after evaluation: %d\n",evaluate(prefix));
            //clear(p,infix);
            //clear(p,prefix);
            break;

            case 0:
            free(p);
            printf("Exiting...\n");
            exit(0);

            default:
            printf("Invalid Choice! Please Enter Again!\n");

        }
    }
}