#ifndef LINKED_LIST_V1_H
#define LINKED_LIST_V1_H

typedef struct LLNode {
    int data;
    struct LLNode* next;
} LLNode;   

LLNode* create_ll_node(int data);
void insert_at_end_ll(LLNode** head, LLNode** tail, int data);
int delete_from_front_ll(LLNode** head, LLNode** tail);
int is_ll_empty(LLNode* head);
void display_ll(LLNode* head);

#endif