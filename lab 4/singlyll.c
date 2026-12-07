#include <stdio.h>
#include <stdlib.h>
struct Node {
    int data;
    struct Node* next;
};
void insertAtFirst(struct Node** head_ref, int new_data);
void insertAtEnd(struct Node** head_ref, int new_data);
void insertAtPosition(struct Node** head_ref, int new_data, int position);
void displayList(struct Node* node);

int main() {
    struct Node* head = NULL;
    int choice, value, position;
    while (1) {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Insert at First Position\n");
        printf("2. Insert at End of List\n");
        printf("3. Insert at Any Position\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter value to insert at first: ");
                scanf("%d", &value);
                insertAtFirst(&head, value);
                break;
            case 2:
                printf("Enter value to insert at end: ");
                scanf("%d", &value);
                insertAtEnd(&head, value);
                break;
            case 3:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                printf("Enter position (1-based index): ");
                scanf("%d", &position);
                insertAtPosition(&head, value, position);
                break;
            case 4:
                displayList(head);
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
void insertAtFirst(struct Node** head_ref, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    new_node->data = new_data;
    new_node->next = (*head_ref);
    (*head_ref) = new_node;
    printf("Node inserted successfully.\n");
}
void insertAtEnd(struct Node** head_ref, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    struct Node* last = *head_ref;
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    new_node->data = new_data;
    new_node->next = NULL;
    if (*head_ref == NULL) {
        *head_ref = new_node;
        printf("Node inserted successfully.\n");
        return;
    }
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = new_node;
    printf("Node inserted successfully.\n");
}
void insertAtPosition(struct Node** head_ref, int new_data, int position) {
    if (position < 1) {
        printf("Invalid position! Position should be 1 or greater.\n");
        return;
    }
    if (position == 1) {
        insertAtFirst(head_ref, new_data);
        return;
    }
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    new_node->data = new_data;
    struct Node* temp = *head_ref;
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("The previous position does not exist. Element not inserted.\n");
        free(new_node);
        return;
    }
    new_node->next = temp->next;
    temp->next = new_node;
    printf("Node inserted successfully.\n");
}
void displayList(struct Node* node) {
    if (node == NULL) {
        printf("The linked list is empty.\n");
        return;
    }
    printf("Linked List Contents: ");
    while (node != NULL) {
        printf("%d -> ", node->data);
        node = node->next;
    }
    printf("NULL\n");
}
