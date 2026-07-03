#ifndef QUEUE_H
#define QUEUE_H

#include <boolean.h>
#include <LinkedListV1.h>

typedef struct {
    LLNode* head;
    LLNode* tail;
} Queue;

// Initialize an empty queue
void init_queue(Queue* q);
void clear_queue(Queue *q);
int is_queue_empty(Queue* q);
void enqueue(Queue* q, int data);
int dequeue(Queue* q);
int peek(Queue* q);
void display_queue(Queue* q);
int get_queue_length(Queue *q);
int get_node_position(Queue *q, int data);

#endif