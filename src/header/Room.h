#ifndef ROOM_H
#define ROOM_H

#include <Queue.h>

#define ROOM_SUCCESS 1
#define ROOM_FAILURE 0

typedef struct {
    int doctorID;           // ID of assigned doctor (0 if no doctor)
    Queue patientIDs;       // Queue of patient IDs (using LinkedList)
    int capacity;           // Maximum capacity of patients
    Queue patientQueueIDs;  // Queue of patient queue IDs (using LinkedList)
    int queueCapacity;      // Maximum capacity of patient queue
} Room;

/* Room creation/destruction */
Room* create_room(int doctorID, int initialCapacity, int initialQueueCapacity);
void init_room(Room *room);
void destroy_room(Room *room);

/* Patient management */
int add_patient_to_room(Room *room, int patientID);
int remove_patient_from_room(Room *room, int patientID);
int is_room_has_patient(const Room *room, int patientID);

/* Queue management */
int add_patient_to_queue(Room *room, int patientID);
int remove_patient_from_queue(Room *room);

/* Capacity management */
int is_room_full(const Room *room);
int is_queue_full(const Room *room);
boolean is_queue_inside_full(const Room *room);
/* Utility functions */
void clear_room(Room *room);
void print_room(const Room *room);

void convert_row_col_to_room_code(int row, int col, char *roomCode);
void convert_room_code_to_row_col(char roomCode[2], int *row, int *col);

#endif