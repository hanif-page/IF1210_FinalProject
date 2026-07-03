#include <stdio.h>
#include <stdlib.h>
#include <LinkedListV1.h>
#include <Queue.h>

// Initialize an empty queue
void init_queue(Queue* q) {
    if (!q) return;
    
    q->head = q->tail = NULL;
}

void clear_queue(Queue *q){
    if (!q) return;
    
    LLNode* current = q->head;
    while (current) {
        LLNode* next = current->next;
        free(current);
        current = next;
    }
    
    q->head = NULL;
    q->tail = NULL;
}

// Check if the queue is empty
int is_queue_empty(Queue* q) {
    return is_ll_empty(q->head);
}

// Enqueue an element
void enqueue(Queue* q, int data) {
    insert_at_end_ll(&(q->head), &(q->tail), data);
}

// Dequeue an element
int dequeue(Queue* q) {
    return delete_from_front_ll(&(q->head), &(q->tail));
}

// Peek the head element
int peek(Queue* q) {
    if (is_queue_empty(q)) {
        fprintf(stderr, "Queue is empty\n");
        exit(EXIT_FAILURE);
    }
    return q->head->data;
}

// Display the queue
void display_queue(Queue* q) {
    printf("Queue: ");
    display_ll(q->head);
}

int get_queue_length(Queue *q){
    int count = 0;
    LLNode *current = q->head;
    while(current != NULL){
        count++;
        current = current->next;
    }

    return count;
}

int get_node_position(Queue *q, int data){
    int position = 1;
    LLNode *current = q->head;
    while(current->data != data){
        position++;
        current = current->next;
    }
    // current->data contains the passed data
    return position;
}