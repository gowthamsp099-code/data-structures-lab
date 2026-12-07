#include <stdio.h>
#include <stdlib.h>
#define MAX 5
int queue[MAX];
int front = -1;
int rear = -1;
void insert() {
    int patient_id;
    if (rear == MAX - 1) {
        printf("\nOverflow hospital capacity reached \n");
    } else {
        if (front == -1) {
            front = 0;
        }
        printf("\n insert patient_id ");
        scanf("%d", &patient_id);
        rear++;
        queue[rear] = patient_id;
        printf("Inserted %d successfully.\n", patient_id);
    }
}
void delete() {
    if (front == -1 || front > rear) {
        printf("\nUnderflow hospital empty\n");
        front = -1;
        rear = -1;
    } else {
        printf("\n dispatched patient  %d\n", queue[front]);
        front++;
        if (front > rear) {
            front = -1;
            rear = -1;
        }
    }
}
void display() {
    if (front == -1 || front > rear) {
        printf("\n Underflow hospital Empty\n");
        front = -1;
        rear = -1;
    } else {
        printf("\n The current queue of patients is  ");
        for (int i = front; i <= rear; i++) {
            printf("%d ", queue[i]);
        }
        printf("\n");
    }
}
int main() {
    int choice;
    while(1){
        printf("\n1. Insert(enter patient_id)");
        printf("\n2. Delete(dispatching the patient )");
        printf("\n3. Display(current patient queue)");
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

