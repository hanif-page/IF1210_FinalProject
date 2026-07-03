#include <HospitalConfig.h>
#include <global-var.h>
// #include <stdlib.h>

void init_hospital(Hospital *hospital){
    hospital->rows = 0;
    hospital->cols = 0;
    hospital->maxPatients = 0;
    hospital->maxQueue = 0;
    hospital->inventoryCount = 0;
    hospital->inventories = NULL;
    hospital->rooms = NULL;
    hospital->patientWithConsumedMedicine = NULL;
    hospital->patientWithConsumedMedicineCount = 0;
}

Hospital* create_hospital(int rows, int cols, int maxPatients) {
    // Validate input
    if (rows <= 0 || cols <= 0 || maxPatients <= 0) {
        return NULL;
    }

    // Allocate hospital structure
    Hospital *hospital = (Hospital*)malloc(sizeof(Hospital));
    if (!hospital) {
        return NULL;
    }

    // Create the room matrix
    hospital->rooms = create_matrix(rows, cols);
    if (!hospital->rooms) {
        destroy_hospital(&hospital);
        return NULL;
    }

    hospital->maxPatients = maxPatients;
    hospital->inventories = NULL;
    hospital->inventoryCount = 0;

    return hospital;
}

void destroy_hospital(Hospital *hospital) {
    if (!hospital) return;

    printf("P\n");

    // Free the matrix
    if (hospital->rooms) {
        destroy_matrix(hospital->rooms);
    }

    // Free inventories
    if (hospital->inventories) {
        for (int i = 0; i < hospital->inventoryCount; i++) {
            free(hospital->inventories[i].medicineIDs);
        }
        free(hospital->inventories);
    }

    free(hospital);
}

Room* get_hospital_room(Hospital *hospital, int row, int col) {
    if (!hospital || !hospital->rooms) {
        return NULL;
    }
    return get_matrix_item(hospital->rooms, row, col);
}

Room* get_hospital_room_by_doctorID(Hospital *hospital, int doctorID)
{
    if (!hospital || !hospital->rooms) {
        printf("Invalid hospital\n");
        return;
    }

    Matrix *matrix = hospital->rooms;
    for (int i = 0; i < matrix->rows; i++) {
        for(int j = 0; j < matrix->cols; j++){
            Room *room = &matrix->data[i][j];
            if(room && doctorID == room->doctorID){
                return room; // pointer to the actual room the hospital variable
            }
        }
    }

    return NULL;
}

Room *get_hospital_room_by_code(Hospital *hospital, char roomCode[2])
{
    int row, col;
    row = roomCode[0] - 'A';
    col = roomCode[1] - '0' - 1;
    // row and col are work as an index (start from 0)

    if(row >= hospital->rows || col >= hospital->cols){
        return NULL;
    }
    // row < hospital->rows && col < hospital->cols
    return &hospital->rooms->data[row][col];
}

int set_hospital_room(Hospital *hospital, int row, int col, Room room) {
    if (!hospital || !hospital->rooms) {
        return false;
    }
    
    // Validate patient count doesn't exceed maximum
    if (get_queue_length(&hospital->rooms->data[row][col].patientIDs) > hospital->maxPatients) {
        return false;
    }
    
    set_matrix_item(hospital->rooms, row, col, &room);
    return true;
}

Room *get_hospital_room_by_patientID(Hospital *hospital, int patientID, char *roomCode, boolean *isOutside) {
    // Validate input parameters
    if (hospital == NULL || hospital->rooms == NULL || isOutside == NULL) {
        printf("Invalid input parameters\n");
        return NULL;
    }

    Matrix *matrix = hospital->rooms;
    
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            Room *room = &matrix->data[i][j];
            
            // Check patientIDs queue (inside room)
            if (&room->patientIDs != NULL) {  // Check queue exists
                LLNode *current = room->patientIDs.head;
                while (current != NULL) {
                    if (current->data == patientID) {
                        if (roomCode != NULL) {
                            convert_row_col_to_room_code(i, j, roomCode);
                        }
                        *isOutside = false;
                        return room;
                    }
                    current = current->next;
                }
            }
            
            // Check patientQueueIDs queue (outside queue)
            if (&room->patientQueueIDs != NULL) {  // Check queue exists
                LLNode *current = room->patientQueueIDs.head;
                while (current != NULL) {
                    if (current->data == patientID) {
                        if (roomCode != NULL) {
                            convert_row_col_to_room_code(i, j, roomCode);
                        }
                        *isOutside = true;
                        return room;
                    }
                    current = current->next;
                }
            }
        }
    }
    
    // printf("Patient ID %d not found in any room\n", patientID);
    return NULL;
}

void print_hospital(Hospital *hospital) {
    if (!hospital || !hospital->rooms) {
        printf("Invalid hospital structure\n");
        return;
    }

    printf("Hospital Layout (%d x %d)\n", 
           hospital->rooms->rows, hospital->rooms->cols);
    printf("Max patients per room: %d\n", hospital->maxPatients);
    printf("Max patient queue per room: %d\n", hospital->maxQueue);
    
    // Print the matrix of rooms
    print_matrix(hospital->rooms);
    
    // Print inventories if they exist
    if (hospital->inventoryCount > 0 && hospital->inventories) {
        printf("\nPatient Inventories:\n");
        for (int i = 0; i < hospital->inventoryCount; i++) {
            printf("Patient ID: %d has %d medicines ", hospital->inventories[i].patientID, hospital->inventories[i].medicineCount);
            printf("(");
            for(int med = 0; med < hospital->inventories[i].medicineCount; med++){
                printf("%d ", hospital->inventories[i].medicineIDs[med]);
            }
            printf(")\n");
        }
    }

    // Print patient with consumed medicine if they exist
    if (hospital->patientWithConsumedMedicineCount > 0 && hospital->patientWithConsumedMedicine) {
        printf("\nPatient With Consumed Medicine:\n");
        for (int i = 0; i < hospital->patientWithConsumedMedicineCount; i++) {
            printf("Patient ID: %d has %d medicines\n", hospital->patientWithConsumedMedicine[i].patientID, hospital->patientWithConsumedMedicine[i].medicineCount);
            // printf("(");
            displayStack(hospital->patientWithConsumedMedicine[i].medicineIDs);
            // for(int med = 0; med < hospital->patientWithConsumedMedicine[i].medicineCount; med++){
            //     // printf("%d ", hospital->patientWithConsumedMedicine[i].medicineIDs);
            // }
            // printf(")\n");
        }
    }
}