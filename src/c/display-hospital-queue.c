#include <global-var.h>
#include <display-hospital-queue.h>
#include <denah-hospital.h>
#include <Matrix.h>
#include <Room.h>

void print_available_room(Matrix *matrix) {
    if (!matrix || !matrix->data) {
        printf("Invalid matrix\n");
        return;
    }
    
    for (int row = 0; row < matrix->rows; row++) {
        // Check if row exists (forgot to be commented, otherwise it will skip some of the row data)
        // if (!matrix->data[row]) {
        //     printf("[ NULL row %d ]\n", row);
        //     continue;
        // }
        
        for (int col = 0; col < matrix->cols; col++) {
            Room *room = get_hospital_room(&hospital, row, col);

            if(room->doctorID > 0){
                char roomCode[3];
                char patientUsername[MAX_STRING];
                convert_row_col_to_room_code(row, col, roomCode);
                
                printf("============ %s ============\n", roomCode);
                printf("Kapasitas   : %d\n", room->capacity);
                printf("Dokter      : Dr. %s\n", get_user_by_id(room->doctorID).username);
                
                printf("Pasien di dalam ruangan:\n");
                if(is_queue_empty(&room->patientIDs)){
                    strcpy(patientUsername, "  Tidak ada pasien di dalam ruangan saat ini.\n");
                    printf("%s", patientUsername);
                }
                else{
                    int counter = 1;
                    LLNode* current = room->patientIDs.head;
                    while(current != NULL){
                        strcpy(patientUsername, get_user_by_id(current->data).username);
                        printf("  %d. %s\n", counter++, patientUsername);
                        current = current->next;
                    }
                }
                
                printf("Pasien di antrian:\n");
                if(is_queue_empty(&room->patientQueueIDs)){
                    strcpy(patientUsername, "  Tidak ada pasien di antrian saat ini.\n");
                    printf("%s", patientUsername);
                }
                else{
                    int counter = 1;
                    LLNode* current = room->patientQueueIDs.head;
                    while(current != NULL){
                        strcpy(patientUsername, get_user_by_id(current->data).username);
                        printf("  %d. %s\n", counter++, patientUsername);
                        current = current->next;
                    }
                }

                if((row != matrix->rows - 1) || (col != matrix->cols - 1)) printf("\n");
            }
        }
        // printf("\n");
    }
}

void display_hospital_queue (){
    print_two_eyes();
    // printing the full denah
    print_denah();

    printf("\n");

    print_available_room(&hospital.rooms);
}