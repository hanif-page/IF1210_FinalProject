#include "Room.h"
#include "global-var.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Room* create_room(int doctorID, int initialPatientCapacity, int initialQueueCapacity) {
    Room *room = (Room*)malloc(sizeof(Room));
    if (!room) return NULL;

    room->doctorID = doctorID;
    
    /* Initialize patient queue */
    init_queue(&room->patientIDs);
    
    /* Initialize waiting queue */
    init_queue(&room->patientQueueIDs);

    /* Set room capacity within bounds */
    if (initialPatientCapacity <= 0) {
        room->capacity = 1;
    } else if (initialPatientCapacity > MAX_PATIENTS_PER_ROOM) {
        room->capacity = MAX_PATIENTS_PER_ROOM;
    } else {
        room->capacity = initialPatientCapacity;
    }

    /* Set queue capacity within bounds */
    if (initialQueueCapacity <= 0) {
        room->queueCapacity = 1;
    } else if (initialQueueCapacity > MAX_PATIENTS_PER_ROOM) {
        room->queueCapacity = MAX_PATIENTS_PER_ROOM;
    } else {
        room->queueCapacity = initialQueueCapacity;
    }
    
    return room;
}

void init_room(Room *room){
    if(!room) return NULL;

    room->doctorID = 0;
    init_queue(&room->patientIDs);
    init_queue(&room->patientQueueIDs);
 
    /* Set room capacity within bounds */
    room->capacity = 0;
    room->queueCapacity = 0;
    
    return room;
}

void destroy_room(Room *room) {
    if (!room) return;
    
    /* Free all patients in the room queue */
    while (!is_queue_empty(&room->patientIDs)) {
        dequeue(&room->patientIDs);
    }
    
    /* Free all patients in the waiting queue */
    while (!is_queue_empty(&room->patientQueueIDs)) {
        dequeue(&room->patientQueueIDs);
    }
    
    free(room);
}

int add_patient_to_room(Room *room, int patientID) {
    if (!room || is_room_full(room)) {
        return ROOM_FAILURE;
    }
    
    /* Check if patient already exists */
    if (is_room_has_patient(room, patientID)) {
        return ROOM_FAILURE;
    }
    
    enqueue(&room->patientIDs, patientID);
    return ROOM_SUCCESS;
}

int remove_patient_from_room(Room *room, int patientID) {
    if (!room || is_queue_empty(&room->patientIDs)) {
        return ROOM_FAILURE;
    }
    
    /* Temporary queue to hold patients while searching */
    Queue tempQueue;
    init_queue(&tempQueue);
    int found = 0;
    
    /* Search for the patient */
    while (!is_queue_empty(&room->patientIDs)) {
        int current = dequeue(&room->patientIDs);
        if (current == patientID) {
            found = 1;
            break;
        }
        enqueue(&tempQueue, current);
    }
    
    /* Put remaining patients back */
    while (!is_queue_empty(&tempQueue)) {
        enqueue(&room->patientIDs, dequeue(&tempQueue));
    }
    
    return found ? ROOM_SUCCESS : ROOM_FAILURE;
}

int is_room_has_patient(const Room *room, int patientID) {
    if (!room) return ROOM_FAILURE;
    
    /* Need to peek through the queue */
    LLNode* current = room->patientIDs.head;
    while (current != NULL) {
        if (current->data == patientID) {
            return ROOM_SUCCESS;
        }
        current = current->next;
    }
    return ROOM_FAILURE;
}

int add_patient_to_queue(Room *room, int patientID) {
    if (!room || is_queue_full(room)) {
        return ROOM_FAILURE;
    }
    
    /* Check if patient already in queue */
    LLNode* current = room->patientQueueIDs.head;
    while (current != NULL) {
        if (current->data == patientID) {
            return ROOM_FAILURE;
        }
        current = current->next;
    }
    
    enqueue(&room->patientQueueIDs, patientID);
    return ROOM_SUCCESS;
}

int remove_patient_from_queue(Room *room) {
    if (!room || is_queue_empty(&room->patientQueueIDs)) {
        return -1; /* Return invalid ID if queue is empty */
    }
    return dequeue(&room->patientQueueIDs);
}

int is_room_full(const Room *room) {
    if (!room) return ROOM_FAILURE;
    /* Count patients by traversing the queue */
    int count = 0;
    LLNode* current = room->patientIDs.head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return (count >= room->capacity) ? ROOM_SUCCESS : ROOM_FAILURE;
}

int is_queue_full(const Room *room) {
    if (!room) return ROOM_FAILURE;
    /* Count queued patients by traversing the queue */
    int count = 0;
    LLNode* current = room->patientQueueIDs.head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return (count >= room->queueCapacity) ? ROOM_SUCCESS : ROOM_FAILURE;
}

boolean is_queue_inside_full(const Room *room){
    if(!room) return false;

    int count = 0;
    LLNode* current = room->patientIDs.head;
    while(current != NULL){
        count++;
        current = current->next;
    }

    return (count >= room->capacity) ? ROOM_SUCCESS : ROOM_FAILURE;
}

void clear_room(Room *room) {
    if (!room) return;
    /* Clear patient queue */
    while (!is_queue_empty(&room->patientIDs)) {
        dequeue(&room->patientIDs);
    }
    /* Clear waiting queue */
    while (!is_queue_empty(&room->patientQueueIDs)) {
        dequeue(&room->patientQueueIDs);
    }
}

void print_room(const Room *room) {
    if (!room) {
        printf("Invalid room\n");
        return;
    }
    
    printf("Room - Doctor: %d\n", room->doctorID);
    
    /* Print patients in room */
    printf("Patients (%d/%d): ", 
           is_queue_empty(&room->patientIDs) ? 0 : get_queue_length(&room->patientIDs), 
           room->capacity);
    LLNode* current = room->patientIDs.head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
    
    /* Print patients in queue */
    printf("Queue (%d/%d): ", 
           is_queue_empty(&room->patientQueueIDs) ? 0 : get_queue_length(&room->patientQueueIDs), 
           room->queueCapacity);
    current = room->patientQueueIDs.head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

/* ... (rest of the functions remain the same) ... */

void convert_row_col_to_room_code(int row, int col, char *roomCode) 
{
    // Convert row to letter (0->A, 1->B, etc.)
    roomCode[0] = (char)(row + 'A');
    
    // Convert column to number (0->1, 1->2, etc.)
    roomCode[1] = (char)(col + '1');
    
    // Null-terminate the string
    roomCode[2] = '\0';
}

void convert_room_code_to_row_col(char roomCode[2], int *row, int *col)
{
    *row = roomCode[0] - 'A';
    *col = roomCode[1] - '0' - 1;
}