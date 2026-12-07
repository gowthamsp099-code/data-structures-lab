#include <stdio.h>
#include <stdlib.h>
struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};
void insertFirst(struct Node** head_ref, int value);
void insertEnd(struct Node** head_ref, int value);
void insertPosition(struct Node** head_ref, int position, int value);
void deleteNode(struct Node** head_ref, int value);
void displayList(struct Node* head);
int main() {
    struct Node* head = NULL;
    int choice, val, pos;
    while (1) {
        printf("\n1.Insert First\n2.Insert End\n3.Insert Position\n4.Delete\n5.Display\n6.Exit\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insertFirst(&head, val);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertEnd(&head, val);
                break;
            case 3:
                printf("Enter position: ");
                scanf("%d", &pos);
                printf("Enter value: ");
                scanf("%d", &val);
                insertPosition(&head, pos, val);
                break;
            case 4:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                deleteNode(&head, val);
                break;
            case 5:
                displayList(head);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
void insertFirst(struct Node** head_ref, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Allocation failed\n");
        return;
    }
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = *head_ref;
    if (*head_ref != NULL) {
        (*head_ref)->prev = newNode;
    }
    *head_ref = newNode;
}
void insertEnd(struct Node** head_ref, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Allocation failed\n");
        return;
    }
    newNode->data = value;
    newNode->next = NULL;
    if (*head_ref == NULL) {
        newNode->prev = NULL;
        *head_ref = newNode;
        return;
    }
    struct Node* temp = *head_ref;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
}
void insertPosition(struct Node** head_ref, int position, int value) {
    if (position < 1) {
        printf("Invalid position\n");
        return;
    }
    if (position == 1) {
        insertFirst(head_ref, value);
        return;
    }
    struct Node* temp = *head_ref;
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Invalid position\n");
        return;
    }
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Allocation failed\n");
        return;
    }
    newNode->data = value;
    newNode->next = temp->next;
    newNode->prev = temp;
    if (temp->next != NULL) {
        temp->next->prev = newNode;
    }
    temp->next = newNode;
}
void deleteNode(struct Node** head_ref, int value) {
    if (*head_ref == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node* current = *head_ref;
    while (current != NULL && current->data != value) {
        current = current->next;
    }
    if (current == NULL) {
        printf("Not found\n");
        return;
    }
    if (current == *head_ref) {
        *head_ref = current->next;
    }
    if (current->next != NULL) {
        current->next->prev = current->prev;
    }
    if (current->prev != NULL) {
        current->prev->next = current->next;
    }
    free(current);
}
void displayList(struct Node* head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node* last = NULL;
    printf("Forward: ");
    while (head != NULL) {
        printf("%d -> ", head->data);
        last = head;
        head = head->next;
    }
    printf("NULL\n");
    printf("Backward: ");
    while (last != NULL) {
        printf("%d -> ", last->data);
        last = last->prev;
    }
    printf("NULL\n");
}
