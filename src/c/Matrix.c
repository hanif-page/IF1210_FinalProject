#include <Matrix.h>
#include <global-var.h>
#include <stdlib.h>
#include <stdio.h>
#include <Room.h>

Matrix* create_matrix(int rows, int cols) {
    // Validate input dimensions
    if (rows <= 0 || cols <= 0) {
        return NULL;
    }

    // Allocate matrix structure
    Matrix* matrix = (Matrix*)malloc(sizeof(Matrix));
    if (!matrix) {
        return NULL;
    }
    
    matrix->rows = rows;
    matrix->cols = cols;
    
    // Allocate row pointers
    matrix->data = (Room***)malloc(rows * sizeof(Room**));
    if (!matrix->data) {
        free(matrix);
        return NULL;
    }
    
    // Initialize all row pointers to NULL
    for (int i = 0; i < rows; i++) {
        matrix->data[i] = NULL;
    }
    
    // Allocate column pointers for each row
    for (int i = 0; i < rows; i++) {
        matrix->data[i] = (Room**)malloc(cols * sizeof(Room)); // when use sizeof(*R), it cause a bug that I was stuck for 4 hours LOL.
        if (!matrix->data[i]) {
            // Cleanup already allocated memory if allocation fails
            for (int j = 0; j < i; j++) {
                free(matrix->data[j]);
            }
            free(matrix->data);
            free(matrix);
            return NULL;
        }
    }

    // print_matrix(matrix);
    
    return matrix;
}

void destroy_matrix(Matrix* matrix) {
    if (!matrix) return;
    
    // Free each room and then each row
    if (matrix->data) {
        for (int i = 0; i < matrix->rows; i++) {
            if (matrix->data[i]) {
                for (int j = 0; j < matrix->cols; j++) {
                    if (&matrix->data[i][j]) { // edited
                        destroy_room(&matrix->data[i][j]); // edited
                    }
                }
                free(matrix->data[i]);
            }
        }
        free(matrix->data);
    }
    
    free(matrix);
}

Room* get_matrix_item(Matrix* matrix, int row, int col) {
    // Check for null matrix and valid indices
    if (!matrix || !matrix->data || 
        row < 0 || row >= matrix->rows || 
        col < 0 || col >= matrix->cols) {
        return NULL;
    }
    
    // Check if row exists
    if (!matrix->data[row]) {
        return NULL;
    }
    
    return &matrix->data[row][col];
}

void set_matrix_item(Matrix* matrix, int row, int col, Room *room) {
    // Check for null matrix and valid indices
    if (!matrix || !matrix->data || 
        row < 0 || row >= matrix->rows || 
        col < 0 || col >= matrix->cols) {
        return 0; // Failure
    }
    
    // Check if row exists
    if (!matrix->data[row]) {
        return 0; // Failure
    }
    
    // below if statement is commented because the matrix->data[row][col] caused an error

    // Free existing room if present
    // if (matrix->data[row][col]) {
    //     destroy_room(&matrix->data[row][col]); // edited
    // }

    matrix->data[row][col] = *room; // my guess, this is the start of the broke data
}

void print_matrix(Matrix* matrix) {
    if (!matrix || !matrix->data) {
        printf("Invalid matrix\n");
        return;
    }
    
    printf("Matrix Layout (%d x %d):\n", matrix->rows, matrix->cols);
    for (int i = 0; i < matrix->rows; i++) {
        // Check if row exists
        if (!matrix->data[i]) {
            printf("[ NULL row %d ]\n", i);
            continue;
        }
        
        // printf("lol");
        for (int j = 0; j < matrix->cols; j++) {
            Room* room = &matrix->data[i][j];
            if (!&matrix->data[i][j]) {
                printf("[ NULL ], ");
                continue;
            }
            // printf("lol2");
            
            printf("DoctorID: %d ", matrix->data[i][j].doctorID);
            
            // Print patients in room
            printf("Patients: [");
            LLNode* patientNode = room->patientIDs.head;
            while (patientNode) {
                printf("%d", patientNode->data);
                patientNode = patientNode->next;
                if (patientNode) printf(", ");
            }
            printf("] ");
            
            // Print patients in queue
            printf("Queue: [");
            LLNode* queueNode = room->patientQueueIDs.head;
            while (queueNode) {
                printf("%d", queueNode->data);
                queueNode = queueNode->next;
                if (queueNode) printf(", ");
            }
            printf("], ");
        }
        printf("\n");
    }
}