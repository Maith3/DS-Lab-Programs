//8

#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct{
    int stack[MAX];
    int top;
}stk;

int flag=0;

void display(char*arr){
    int i=0;

    while (arr[i]!='\0')
    {
        printf("%c",arr[i]);
        i++;
    }
}

void push(stk*p,char ch){
    if(p->top==MAX-1){
        printf("STACK OVERFOW\n");
        return;
    }
    p->stack[++p->top]=ch;
}

char pop(stk*p){
    if(p->top==-1){
        printf("STACK UNDERFLOW\n");
        return;
    }
    return p->stack[p->top--];
}

char peek(stk*p){
    if(p->top==-1){
        printf("STACK EMPTY\n");
        return;
    }
    return p->stack[p->top];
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

void conversion(stk*p,char*infix,char*postfix){
    int i=0,j=0;
    p->top=-1;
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
            if(p->top!=-1 && precedence(ch)>=precedence(peek(p))){
                push(p,ch);
            }
            else{
                while(p->top!=-1 && precedence(peek(p))>precedence(ch)){
                    postfix[j++]=pop(p);
                }
                push(p,ch);
            }
            break;

            default:
            postfix[j++]=ch;
        }
        i++;
    }
    while(p->top!=-1){
        postfix[j++]=pop(p);
    }
    postfix[j]='\0';
}

void validity(stk*p,char*infix){
    int i=0;
    p->top=-1;
    while(infix[i]!='\0'){
        char ch=infix[i];
        switch(ch){
            case '(':
            push(p,ch);
            break;

            case ')':
            if(p->top==-1){
                printf("Invalid Expression!...\n");
                clear(infix);
                return;
            }
            if(peek(p)=='('){
                pop(p);
            }
            else{
                printf("Invalid Expression!...\n");
                clear(infix);
                return;
            }
            break;

            default:
            i++;
            continue;

        }
        i++;
    }

    if(p->top!=-1){
        printf("Invaid Expression!...\n");
        clear(infix);
        return;
    }
    else{
        printf("Valid Expression!...\n");
    }
}

void clear(char*arr){
    int i=0;
    while(arr[i]!='\0'){
        arr[i]='\0';
        i++;
    }
}

int evaluate(stk*p,char*postfix){
    int i=0;
    int a,b,res;
    while(postfix[i]!='\0'){
        char ch=postfix[i];
        if(isdigit(ch)){
            push(p,ch-'0');
        }
        else{
            b=pop(p);
            a=pop(p);

            switch(ch){
                case '+':
                res=a+b;
                break;

                case '-':
                res=a-b;
                break;

                case '*':
                res=a*b;
                break;

                case '/':
                res=a/b;
                break;

                case '^':
                res=pow(a,b);
                break;

            }
            push(p,res);
        }
        i++;
    }

    return pop(p);
}

void main(){
    char infix[MAX],postfix[MAX];

    stk*p=(stk*)malloc(sizeof(stk));
    if(p==NULL){
        printf("Memory allocation failed");
        return;
    }
    p->top=-1;

    int ch;
    for(;;){
        printf("\nENTER:\n1. To enter infix expression\n2. To convert infix to postfix expression\n3. To display\n4. To evaluate\n0. To EXIT\n");
        printf("Enter your choice from above: ");
        scanf("%d",&ch);

        switch(ch){
            case 1:
            printf("Enter infix expression: ");
            getchar();
            scanf("%99[^\n]",infix);
            getchar();
            validity(p,infix);
            break;

            case 2:
            conversion(p,infix,postfix);
            printf("Conversion Completed...\n");
            break;

            case 3:
            printf("Infix Expression:\n");
            display(infix);

            printf("\nPostfix Expression:\n");
            display(postfix);

            break;

            case 4:
            printf("Evaluation result of postfix expression: %d\n",evaluate(p,postfix));
            clear(infix);
            clear(postfix);
            break;

            case 0:
            printf("EXITING...\n");
            exit(0);

            default:
            printf("Invalid Choice! Please Enter Again!\n");


        }
    }
}