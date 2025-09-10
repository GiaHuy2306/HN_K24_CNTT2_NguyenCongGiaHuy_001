#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    char action;
    char value;
}Operation;

typedef struct {
    Operation data[MAX];
    int top;
}Stack;

void init (Stack *s) {
    s->top = -1;
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

int isFull(Stack* s) {
    return s->top == MAX - 1;
}

void push (Stack* s, Operation op) {
    if(!isFull(s)) {
        s->data[++s->top] = op;
    }
}

Operation pop (Stack* s) {
    Operation op = {'N', '\0'};
    if (!isEmpty(s)) {
        op = s->data[s->top--];
    }
    return op;
}

Operation peek (Stack* s) {
    Operation op = {'N', '\0'};
    if (!isEmpty(s)) {
        op = s->data[s->top];
    }
}

int main () {
    char text[MAX] = "";
    int choice;
    char c;
    Stack undoStack, redoStack;
    init(&undoStack);
    init (&redoStack);
    do
    {
        printf("Text Editor\n");
        printf("1. Insert\n");
        printf("2. Undo\n");
        printf("3. Redo\n");
        printf("4. Display\n");
        printf("5. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
        case 1:
            printf("Nhap ki tu can chen: ");
            scanf("%c", &c);

            int len = strlen(text);
            text[len] = c;
            text[len+1] = '\0';

            Operation op = {('I', c)};
            push(&undoStack, op);

            init(&redoStack);
            break;
        case 2:
            if(!isEmpty(&undoStack)) {
                Operation lastOp = pop(&undoStack);
                if (lastOp.action == 'I') {
                    int len = strlen(text);
                    if (len > 0) {
                        text[len - 1] = '\0';
                    }
                    push(&redoStack, lastOp);
                }else {
                    printf("Khong co thao tac de undo");
                }
            }
            break;
        case 3:
            if(!isEmpty(&redoStack)) {
                Operation redoOp = pop(&redoStack);
                if (redoOp.action == 'I') {
                    int len = strlen(text);
                        text[len] = redoOp.value;
                        text[len + 1] = '\0';
                        push(&undoStack, redoOp);
                }else {
                    printf("Khong co thao tac de redo");
                }
            }
            break;
        case 4:
            printf("Van ban hien tai: %s \n", text);
            break;
        case 5:
            printf("Ban da thoat chuong trinh\n");
            break;
        default:
            break;
        }
    } while (choice != 5);
    return 0;
}