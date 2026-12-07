#include <stdio.h>
#include <stdlib.h>
#define MAX 5
int queue[MAX];
int front = -1;
int rear = -1;
void insert() {
    int item;
    if ((front == 0 && rear == MAX - 1) || (rear == (front - 1) % (MAX - 1))) {
        printf("\nQueue Overflow! Cannot insert more elements.\n");
    } else {
        printf("\nEnter the element to insert: ");
        scanf("%d", &item);
        if (front == -1) {
            front = 0;
            rear = 0;
        }
        else if (rear == MAX - 1 && front != 0) {
            rear = 0;
        } else {
            rear++;
        }

        queue[rear] = item;
        printf("Inserted %d successfully.\n", item);
    }
}
void delete() {
    if (front == -1) {
        printf("\nQueue Empty! Underflow condition. No elements to delete.\n");
    } else {
        printf("\nDeleted element: %d\n", queue[front]);
        if (front == rear) {
            front = -1;
            rear = -1;
        }
        else if (front == MAX - 1) {
            front = 0;
        } else {
            front++;
        }
    }
}
void display() {
    if (front == -1) {
        printf("\nQueue is Empty!\n");
        return;
    }
    printf("\nQueue elements are: ");
    int i = front ;
   while(1) {
            printf("%d ", queue[i]);
            if (i == rear ){break;}
            i=(i+1)%MAX;
        }
    printf("\n");
}
int main() {
    int choice;
   while (1) {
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
                printf("\nExiting program.\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}
