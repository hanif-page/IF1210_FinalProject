#include <denah-hospital.h>
#include <get-input.h>
#include <global-var.h>
#include <UserData.h>

static void print_horizontal_line(int cols){
    printf("   ");
    printf("+");

    for(int i = 0; i < cols; i++){
        printf("-----+");
    }
    printf("\n");   
}

static void print_room_row(int cols, int nthRow)
{
    if(nthRow == 0){
        // print the header

        printf("    ");
        for(int i = 1; i <= cols; i++){
            printf("  %d   ", i); // printf("  {nth}   ") with range of [1, panjang]
        }
    }
    else{
        char ascii_char = (char) (nthRow + 64); // converting the nthLebar+64 to a character, nthLebar are [1, lebar]
    
        // printing " A |"
        printf(" %c |", ascii_char);
    
        // printing "  A{number}  |" on each iteration
        for(int i = 1; i <= cols; i++){
            printf(" ");
            printf("%c%d", ascii_char, i);
            printf("  |");
        }
    }
    printf("\n");
}

void print_denah()
{
    printf("\n");

    for(int i = 0; i <= hospital.rows; i++){
        print_room_row(hospital.cols, i);
        print_horizontal_line(hospital.cols);
    }
}

void print_ruangan()
{
    char roomCode[2];
    scanf("%s", roomCode);

    int row, col;
    row = roomCode[0] - 'A';
    col = roomCode[1] - '0' - 1;

    char doctorUsername[MAX_STRING];
    char patientUsername[MAX_STRING];

    Room *assignedRoom = get_hospital_room_by_code(&hospital, roomCode);
    if (!assignedRoom) {
        printf("\nRuangan tidak valid!\n");
        return;
    }

    printf("\n--- Detail Ruangan %s ---\n", roomCode);
    printf("Kapasitas   : %d\n", assignedRoom->capacity);
    
    if(assignedRoom->doctorID == 0){
        strcpy(doctorUsername, "-");
    }
    else{
        strcpy(doctorUsername, get_user_by_id(assignedRoom->doctorID).username);
    }
    
    printf("Dokter      : Dr. %s\n", doctorUsername);
    printf("Pasien di dalam ruangan:\n");
    
    if(is_queue_empty(&assignedRoom->patientIDs)){
        strcpy(patientUsername, "  Tidak ada pasien di dalam ruangan saat ini.\n");
        printf("%s", patientUsername);
    }
    else{
        LLNode *current = assignedRoom->patientIDs.head;
        int count = 1;
        while(current != NULL){
            strcpy(patientUsername, get_user_by_id(current->data).username);
            printf("  %d. %s\n", count++, patientUsername);
            current = current->next;
        }
    }
    
    printf("-------------------------\n");
}