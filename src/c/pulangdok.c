#include <pulangdok.h>
#include <global-var.h>

void next_patient(Queue *patientIDs, Queue *patientQueueIDs) {
    if (patientIDs == NULL || patientQueueIDs == NULL) return;
    
    dequeue(patientIDs);
    if (!is_queue_empty(patientQueueIDs)) {
        enqueue(patientIDs, patientQueueIDs->head->data);
        dequeue(patientQueueIDs);
    }
}

void check_medicine_consumption_validity(DiseaseMedicineMap *dmm, Stack *s, int diseaseID, UserData *pUser, ConsumedMedicine *cm){
    // loop through the drinking order of the needed medicine and compare it with the stack element

    // getting the ordered medicine ID first
    int orderedMedicineIDs;
    DiseaseMedicineMapEntry* medicineEntry = get_disease_medicine_map_entry_by_diseaseID(diseaseID, dmm);

    if(medicineEntry == NULL){
        printf("Urutan Konsumsi Obat Untuk Penyakit Tidak Ditemukan!\n");
        return;
    }

    if(medicineEntry->medicineCount != s->TOP + 1){
        printf("Jumlah Obat Yang Harus Dikonsumsi dan Jumlah Obat Yang Telah Dikonsumsi Tidak Sesuai!\n");
        return;
    }

    boolean isValid = true;
    for(int order = 0; order < medicineEntry->medicineCount; order++){
        if(medicineEntry->orderedByDrinkingOrderMedicineIDs[order] != s->T[order]){
            isValid = false; break;
        }
    }

    if(isValid){
        // moving the queue;
        char roomCode[3];
        boolean isOutside = false;
        Room *room = get_hospital_room_by_patientID(&hospital, currentUser.id, roomCode, &isOutside);

        if(room == NULL){
            printf("Ruangan Tidak Ditemukan!\n");
            return;
        }
        else{
            if(!isOutside){
                // print success
                printf("\nSelamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
                
                pUser->isInQueue = false;
                pUser->isDiagnosed = false;
                pUser->isGotMedicine = false;

                delete_user_consume_medicine_by_patientID(cm, currentUser.id, true);

                next_patient(&room->patientIDs, &room->patientQueueIDs);
                return;
            }
            else{
                printf("Terdapat kesalahan pada pencarian ruangan!\n");
                return;
            }
        }
    }
    else{
        printf("\nMaaf, tapi kamu masih belum bisa pulang!\n");

        printf("\nUrutan peminuman obat yang diharapkan:\n");
        for(int order = 0; order < medicineEntry->medicineCount; order++){
            printf("%s", get_medicine_by_medicineID(medicineEntry->orderedByDrinkingOrderMedicineIDs[order])->medicineName);
            if(order+1 < medicineEntry->medicineCount){
                printf(" -> ");
            }
        }
        printf("\n\n");
        printf("Urutan obat yang kamu minum\n");
        for(int i = 0; i <= s->TOP; i++){
            printf("%s", get_medicine_by_medicineID(s->T[i])->medicineName);
            if(i+1 <= s->TOP){
                printf(" -> ");
            }
        }
        printf("\n\n");

        printf("Silahkan kunjungi dokter untuk meminta penawar yang sesuai !\n");
        return;
    }
}

void pulangdok(){
    print_arrow_to_house_question();
    UserData *pUser = get_pUser_by_id(currentUser.id);

    if(!pUser->isDiagnosed || !pUser->isGotMedicine){
        printf("\nKamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    printf("\nDokter sedang memeriksa keadaanmu...\n");

    if(pUser->isDiagnosed && pUser->isGotMedicine && strcmp(pUser->riwayatPenyakit, "") == 0){
        printf("Kamu tidak memiliki penyakit. Silahkan pulang dan semoga sehat selalu!\n");

        pUser->isInQueue = false;
        pUser->isDiagnosed = false;
        pUser->isGotMedicine = false;

        // moving the queue;
        char roomCode[3];
        boolean isOutside = false;

        Room *room = get_hospital_room_by_patientID(&hospital, currentUser.id, roomCode, &isOutside);

        ConsumedMedicine *cm = get_consumed_medicine_by_patientID(currentUser.id);

        if(cm != NULL){
            delete_user_consume_medicine_by_patientID(cm, currentUser.id, true);
        }

        next_patient(&room->patientIDs, &room->patientQueueIDs);
        
        return;
    }

    MedicineInventory *mi = get_medicine_inventory_by_patientID(currentUser.id);
    ConsumedMedicine *cm = get_consumed_medicine_by_patientID(currentUser.id);

    // initial mi is NULL, but there's a consumed medicine
    if(mi == NULL){
        // check the medicine drinking order consumption of the user (because if isDiagnosed true and isGotMedicine true, then the user must be consumed all its medicine)
        
        check_medicine_consumption_validity(&diseaseToMedicineMap, &cm->medicineIDs, get_diseaseID_by_diseaseName(pUser->riwayatPenyakit), pUser, cm);
        return;
    }
    else{
        if(mi->medicineCount > 0){
            printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
            return;
        }
        else{
            check_medicine_consumption_validity(&diseaseToMedicineMap, &cm->medicineIDs, get_diseaseID_by_diseaseName(pUser->riwayatPenyakit), pUser, cm);
            return;
        }
    }

}