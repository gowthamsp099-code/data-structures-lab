#include <stdio.h>
#include <stdlib.h>
#define MAX 5
int stack[MAX];
int top = -1;
void push() {
    int item;
    if (top == MAX - 1) {
        printf("\nStack Overflow! Cannot push more elements.\n");
    } else {
        printf("\nEnter the element to push: ");
        scanf("%d", &item);
        top++;
        stack[top] = item;
        printf("Pushed %d successfully.\n", item);
    }
}
void pop() {
    if (top == -1) {
        printf("\nStack Empty! Underflow condition. No elements to pop.\n");
    } else {
        printf("\nPopped element: %d\n", stack[top]);
        top--;
    }
}
void peek() {
    if (top == -1) {
        printf("\nStack is Empty! No top element to peek.\n");
    } else {
        printf("\nTop element is: %d\n", stack[top]);
    }
}
int main() {
    int choice;
    while(1){
        printf("\n--- Stack Menu ---");
        printf("\n1. Push (Insert)");
        printf("\n2. Pop (Delete)");
        printf("\n3. Peek (View Top)");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push();
                break;
            case 2:
                pop();
                break;
            case 3:
                peek();
                break;
            case 4:
                printf("\nExiting program.\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}
