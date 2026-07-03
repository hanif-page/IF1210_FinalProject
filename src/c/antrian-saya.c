#include <antrian-saya.h>
#include <global-var.h>

void display_specific_patient_queue(){
    print_queue_logo();
    char roomCode[3]; boolean isOutside = false;
    Room *room = get_hospital_room_by_patientID(&hospital, currentUser.id, &roomCode, &isOutside);
    // Room* room = get_hospital_room_by_doctorID(&hospital, currentUser.id);

    if(room != NULL){
        if(!isOutside){
            printf("\nAnda sedang berada di dalam ruangan dokter!\n");
        }
        else{
            printf("\nStatus antrian Anda:\n");

            printf("Dokter: Dr. %s\n", get_user_by_id(room->doctorID).username);
            printf("Ruangan: %s\n", roomCode);
            printf("Posisi antrian: %d dari %d\n", get_node_position(&room->patientQueueIDs, currentUser.id), hospital.maxQueue);
        }
    }
    else{
        printf("\nAnda belum terdaftar dalam antrian check-up!\n");
        printf("Silakan daftar terlebih dahulu dengan command DAFTAR_CHECKUP.\n");
    }
}