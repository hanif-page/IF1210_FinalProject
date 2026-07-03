#include <stdio.h>
#include <string.h>
#include <MapID.h>
#include <HospitalConfig.h>
#include <Room.h>
#include <global-var.h>


void ngobatin() {
    print_healing_logo();
    Room* room = get_hospital_room_by_doctorID(&hospital, currentUser.id);

    if (room == NULL) {
        printf("\nAnda belum ditugaskan di ruangan manapun!\n");
        return;
    }

    if (is_queue_empty(&room->patientIDs)) {
        printf("\nTidak ada pasien untuk diobati!\n");
        return;
    }

    printf("\nDokter sedang mengobati pasien!\n");

    int patientID = room->patientIDs.head->data;
    UserData *pPatient = get_pUser_by_id(patientID);

    if (!pPatient->isDiagnosed) {
        printf("Pasien tidak memiliki penyakit!\nPasien belum didiagnosis, tidak bisa diobati!\n");
        return;
    }

    if (pPatient->isGotMedicine == true) {
        printf("Pasien sudah diberi obat!\n");
        return;
    }

    // Cari diseaseID berdasarkan nama penyakit
    int diseaseID = get_diseaseID_by_diseaseName(pPatient->riwayatPenyakit);

    if (diseaseID == -1) {
        printf("\nPenyakit tidak ditemukan!\n");
        
        pPatient->isGotMedicine = true;

        return;
    }

    printf("Pasien memiliki penyakit %s\n", pPatient->riwayatPenyakit);
    printf("Obat yang harus diberikan:\n");

    boolean isFound = false;

    for(int dID = 1; dID <= MAX_DISEASE; dID++){
        if(dID == diseaseID){
            int entryIdx = dID - 1;
            DiseaseMedicineMapEntry *entry = &diseaseToMedicineMap.entries[entryIdx];

            // Skip empty entries if needed
            if(entry->medicineCount == 0) continue;

            MedicineInventory *mi = get_medicine_inventory_by_patientID(pPatient->id);

            if(mi == NULL){
                hospital.inventories[hospital.inventoryCount].patientID = pPatient->id;
                hospital.inventories[hospital.inventoryCount].medicineCount = entry->medicineCount;
                hospital.inventories[hospital.inventoryCount].medicineIDs = malloc(MAX_MEDICINES_PER_PATIENT * sizeof(int));
            
                for(int order = 0; order < entry->medicineCount; order++){
                    printf("%d. %s\n", order+1, get_medicine_by_medicineID(entry->orderedByDrinkingOrderMedicineIDs[order])->medicineName);
                    isFound = true;
    
                    hospital.inventories[hospital.inventoryCount].medicineIDs[order] = entry->orderedByDrinkingOrderMedicineIDs[order];
                }

            }
            else{
                // mi sudah ada
                mi->medicineCount = entry->medicineCount;
                mi->patientID = pPatient->id;
                for(int order = 0; order < entry->medicineCount; order++){
                    printf("%d. %s\n", order+1, get_medicine_by_medicineID(entry->orderedByDrinkingOrderMedicineIDs[order])->medicineName);
                    isFound = true;
    
                    mi->medicineIDs[order] = entry->orderedByDrinkingOrderMedicineIDs[order];
                }

            }
            hospital.inventoryCount++; // either condition, the inventoryCount will be needed to be incremented


            break;
        }
    }

    if (!isFound) {
        printf("Tidak ada obat untuk penyakit ini.\n");
    }

    pPatient->isGotMedicine = true;
}