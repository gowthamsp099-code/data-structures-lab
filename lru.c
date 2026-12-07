#include <stdio.h>
#include <stdlib.h>

#define MAX_KEY 10001

typedef struct Node {
    int key;
    int val;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct {
    int capacity;
    int size;
    Node* head;          // Dummy head (LRU side)
    Node* tail;          // Dummy tail (MRU side)
    Node* map[MAX_KEY];  // key -> Node*
} LRUCache;

// Helper: create a new node
static Node* createNode(int key, int val) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->val = val;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

// Helper: unlink a node from the doubly linked list
static void removeNode(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

// Helper: insert a node at the back (right before dummy tail)
static void insertAtBack(LRUCache* obj, Node* node) {
    node->prev = obj->tail->prev;
    node->next = obj->tail;
    obj->tail->prev->next = node;
    obj->tail->prev = node;
}

LRUCache* lRUCacheCreate(int capacity) {
    LRUCache* obj = (LRUCache*)calloc(1, sizeof(LRUCache)); // zeroes out map[] to NULL
    obj->capacity = capacity;
    obj->size = 0;

    obj->head = createNode(0, 0);
    obj->tail = createNode(0, 0);
    obj->head->next = obj->tail;
    obj->tail->prev = obj->head;

    return obj;
}

int lRUCacheGet(LRUCache* obj, int key) {
    Node* node = obj->map[key];
    if (node == NULL) {
        return -1;
    }

    // Move accessed node to the back (MRU)
    removeNode(node);
    insertAtBack(obj, node);

    return node->val;
}

void lRUCachePut(LRUCache* obj, int key, int value) {
    Node* node = obj->map[key];

    if (node != NULL) {
        // Key exists: update value and move to back (MRU)
        node->val = value;
        removeNode(node);
        insertAtBack(obj, node);
    } else {
        // New key: create node and insert at back
        Node* newNode = createNode(key, value);
        obj->map[key] = newNode;
        insertAtBack(obj, newNode);
        obj->size++;

        // Evict LRU node (right after dummy head) if over capacity
        if (obj->size > obj->capacity) {
            Node* lru = obj->head->next;
            removeNode(lru);
            obj->map[lru->key] = NULL;
            free(lru);
            obj->size--;
        }
    }
}

void lRUCacheFree(LRUCache* obj) {
    Node* curr = obj->head;
    while (curr != NULL) {
        Node* next = curr->next;
        free(curr);
        curr = next;
    }
    free(obj);
}

int main() {
    LRUCache* cache = lRUCacheCreate(2);

    lRUCachePut(cache, 1, 1);              // cache: [1]
    lRUCachePut(cache, 2, 2);              // cache: [1, 2]
    printf("%d\n", lRUCacheGet(cache, 1)); // returns 1, cache: [2, 1]

    lRUCachePut(cache, 3, 3);              // evicts key 2, cache: [1, 3]
    printf("%d\n", lRUCacheGet(cache, 2)); // returns -1 (not found)

    lRUCachePut(cache, 4, 4);              // evicts key 1, cache: [3, 4]
    printf("%d\n", lRUCacheGet(cache, 1)); // returns -1 (not found)
    printf("%d\n", lRUCacheGet(cache, 3)); // returns 3
    printf("%d\n", lRUCacheGet(cache, 4)); // returns 4

    lRUCacheFree(cache);
    return 0;
}
