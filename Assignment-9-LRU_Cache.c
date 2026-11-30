#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define SIZE 1001
typedef struct Node{
    int key;
    char *data;
    struct Node* prev;
    struct Node* next;
    struct Node* hnext;
} Node;
Node* HashMap[SIZE];
Node* head=NULL;
Node* tail=NULL;
int capacity;
int count=0;
int hash(int key) {
    return ((unsigned int)key) % SIZE;
}
void createCache(int size) {
    while (head != NULL) {
        Node *temp = head;
        head = head->next;
        free(temp->data);
        free(temp);
    }

    capacity = size;
    count = 0;
    head = tail = NULL;

    for (int i = 0; i < SIZE; i++)
        HashMap[i] = NULL;
}
Node *search(int key) {
    Node *temp = HashMap[hash(key)];

    while (temp != NULL) {
        if (temp->key == key)
            return temp;

        temp = temp->hnext;
    }

    return NULL;
}
void insertHash(Node *node) {
    int index = hash(node->key);

    node->hnext = HashMap[index];
    HashMap[index] = node;
}
void deleteHash(int key) {
    int index = hash(key);

    Node **temp = &HashMap[index];

    while (*temp != NULL) {
        if ((*temp)->key == key) {
            *temp = (*temp)->hnext;
            return;
        }

        temp = &((*temp)->hnext);
    }
}
void removeNode(Node *node) {
    if (node->prev != NULL)
        node->prev->next = node->next;
    else
        head = node->next;

    if (node->next != NULL)
        node->next->prev = node->prev;
    else
        tail = node->prev;
}
void addFront(Node *node) {
    node->prev = NULL;
    node->next = head;

    if (head != NULL)
        head->prev = node;
    else
        tail = node;

    head = node;
}
char *copyString(const char *value) {
    char *data = malloc(strlen(value) + 1);

    if (data == NULL)
        exit(EXIT_FAILURE);

    strcpy(data, value);
    return data;
}
char *get(int key) {
    Node *node = search(key);

    if (node == NULL)
        return NULL;

    removeNode(node);
    addFront(node);

    return node->data;
}
void put(int key, const char *value) {
    Node *node = search(key);

    if (node != NULL) {
        char *data = copyString(value);

        free(node->data);
        node->data = data;

        removeNode(node);
        addFront(node);

        return;
    }
    if (count == capacity) {
        Node *temp = tail;

        deleteHash(temp->key);
        removeNode(temp);

        free(temp->data);
        free(temp);
        count--;
    }
    node = malloc(sizeof(Node));

    if (node == NULL)
        exit(EXIT_FAILURE);

    node->key = key;
    node->data = copyString(value);

    node->prev = NULL;
    node->next = NULL;
    node->hnext = NULL;

    addFront(node);
    insertHash(node);

    count++;
}
int main() {
    char command[20];
    char value[1000];

    int key, size;

    while (scanf("%19s", command) == 1) {

        if (strcmp(command, "createCache") == 0) {
            scanf("%d", &size);
            createCache(size);
        }

        else if (strcmp(command, "put") == 0) {
            scanf("%d %999s", &key, value);
            put(key, value);
        }

        else if (strcmp(command, "get") == 0) {
            scanf("%d", &key);

            char *result = get(key);

            if (result == NULL)
                printf("NULL\n");
            else
                printf("%s\n", result);
        }

        else if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    createCache(0);

    return 0;
}
