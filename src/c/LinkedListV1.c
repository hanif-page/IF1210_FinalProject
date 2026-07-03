#include <LinkedListV1.h>
#include <stdio.h>
#include <stdlib.h>

LLNode* create_ll_node(int data)
{
    LLNode* newNode = (LLNode*)malloc(sizeof(LLNode));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}
void insert_at_end_ll(LLNode** head, LLNode** tail, int data)
{
    LLNode* newNode = create_ll_node(data);
    if (*tail == NULL) { // Queue is empty
        *head = *tail = newNode;
    } else {
        (*tail)->next = newNode;
        *tail = newNode;
    }
}
int delete_from_front_ll(LLNode** head, LLNode** tail)
{
    if (*head == NULL) {
    fprintf(stderr, "Queue is empty\n");
    exit(EXIT_FAILURE);
    }
    LLNode* temp = *head;
    int data = temp->data;
    *head = (*head)->next;
    if (*head == NULL) { // Queue is now empty
        *tail = NULL;
    }
    free(temp);
    return data;
}
int is_ll_empty(LLNode* head)
{
    return head == NULL;
}
void display_ll(LLNode* head)
{
    LLNode* current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}