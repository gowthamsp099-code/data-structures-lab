#include <stdio.h>
#include <stdlib.h>
#define MAX 5
int queue[MAX];
int front = -1;
int rear = -1;
void insert() {
    int item;
    if (rear == MAX - 1) {
        printf("\nOverflow\n");
    } else {
        if (front == -1) {
            front = 0;
        }
        printf("\nEnter the element to insert: ");
        scanf("%d", &item);
        rear++;
        queue[rear] = item;
        printf("Inserted %d successfully.\n", item);
    }
}
void delete() {
    if (front == -1 || front > rear) {
        printf("\nUnderflow\n");
        front = -1;
        rear = -1;
    } else {
        printf("\nDeleted element: %d\n", queue[front]);
        front++;
        if (front > rear) {
            front = -1;
            rear = -1;
        }
    }
}
void display() {
    if (front == -1 || front > rear) {
        printf("\nEmpty\n");
        front = -1;
        rear = -1;
    } else {
        printf("\nQueue elements are: ");
        for (int i = front; i <= rear; i++) {
            printf("%d ", queue[i]);
        }
        printf("\n");
    }
}
int main() {
    int choice;
    while(1){
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                insert();
                break;
            case 2:
                delete();
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } printf("program ended ");
    return 0;
}
