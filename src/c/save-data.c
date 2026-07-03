#include <global-var.h>
#include <Set.h>
#include <MedicineInventory.h>
#include <HospitalConfig.h>
#include <Matrix.h>
#include <Room.h>
#include <consumedMedicine.h>
#include <Medicine.h>
#include <check-folder-directory.h>
#include <save-data.h>
#include <Queue.h>

void save_hospital_config(const char folderName[MAX_STRING]) {
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/config.txt", folderName);

    FILE *configFile = fopen(path, "w");
    if (!configFile) {
        perror("Error opening config.txt for writing");
        return;
    }

    // Line 1: Dimensions (rows cols)
    fprintf(configFile, "%d %d\n", hospital.rows, hospital.cols);

    // Line 2: Max patients and Max queue
    fprintf(configFile, "%d %d\n", hospital.maxPatients, hospital.maxQueue);

    // Write room data (lines 3 onwards)
    for (int i = 0; i < hospital.rows * hospital.cols; i++) {
        int row = i / hospital.cols;
        int col = i % hospital.cols;
        
        Room *room = get_matrix_item(hospital.rooms, row, col);
        if (!room) {
            fprintf(configFile, "0\n");  // Empty room
            continue;
        }
        
        // Write doctor ID
        fprintf(configFile, "%d", room->doctorID);
        
        if (room->doctorID > 0) {
            // Write 0 if no patients
            if (is_queue_empty(&room->patientIDs)) {
                fprintf(configFile, " 0\n");
                continue;
            }

            // Write patient IDs from queue
            LLNode *current = room->patientIDs.head;
            while (current) {
                fprintf(configFile, " %d", current->data);
                current = current->next;
            }

            // Write patient queue IDs from queue
            current = room->patientQueueIDs.head;
            while (current) {
                fprintf(configFile, " %d", current->data);
                current = current->next;
            }
        }
        fprintf(configFile, "\n");
    }

    // Write inventory count
    fprintf(configFile, "%d\n", hospital.inventoryCount);
    
    // Write inventories
    if (hospital.inventoryCount > 0 && hospital.inventories != NULL) {
        for (int i = 0; i < hospital.inventoryCount; i++) {
            if(hospital.inventories[i].medicineCount > 0){
                fprintf(configFile, "%d", hospital.inventories[i].patientID);
                
                if (hospital.inventories[i].medicineCount > 0 && 
                    hospital.inventories[i].medicineIDs != NULL) {
                    for (int j = 0; j < hospital.inventories[i].medicineCount; j++) {
                        fprintf(configFile, " %d", hospital.inventories[i].medicineIDs[j]);
                    }
                }
                fprintf(configFile, "\n");
            }
        }
    }

    // Write consumed medicine count
    fprintf(configFile, "%d\n", hospital.patientWithConsumedMedicineCount);
    
    // Write consumed medicines
    if (hospital.patientWithConsumedMedicineCount > 0 && 
        hospital.patientWithConsumedMedicine != NULL) {
        for (int i = 0; i < hospital.patientWithConsumedMedicineCount; i++) {
            if(hospital.patientWithConsumedMedicine[i].medicineCount > 0){
                fprintf(configFile, "%d", hospital.patientWithConsumedMedicine[i].patientID);
                
                // refactor the process of saving data from the stack ADT to the config file
                if (hospital.patientWithConsumedMedicine[i].medicineCount > 0 && 
                    IsEmpty(hospital.patientWithConsumedMedicine[i].medicineIDs) == false) {
                    for (int j = hospital.patientWithConsumedMedicine[i].medicineIDs.TOP; j >= 0; j--) {
                        fprintf(configFile, " %d", hospital.patientWithConsumedMedicine[i].medicineIDs.T[j]);
                    }
                }
                fprintf(configFile, "\n");
            }
        }
    }

    fclose(configFile);
}

void save_user_data(const char folderName[MAX_STRING]) {
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/user.csv", folderName);

    FILE *userFile = fopen(path, "w");
    if (!userFile) {
        perror("Error opening user.csv for writing");
        return;
    }

    // Write CSV header
    fprintf(userFile, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;trombosit\n");

    // Write user data
    for (int i = 0; i < userList.nEff; i++) {
        UserData *user = &userList.buffer[i];
        
        // store the user password in a an encrypted form with caesar cipher algorithm with 5 shift.
        fprintf(userFile, "%d;%s;%s;%s;%s;", 
                user->id, user->username, user->password, user->role, user->riwayatPenyakit);
        
        // Handle numeric fields with proper formatting
        if (user->suhuTubuh != 0.0f) {
            fprintf(userFile, "%.1f;", user->suhuTubuh);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->tekananDarahSistolik != 0) {
            fprintf(userFile, "%d;", user->tekananDarahSistolik);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->tekananDarahDiastolik != 0) {
            fprintf(userFile, "%d;", user->tekananDarahDiastolik);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->detakJantung != 0) {
            fprintf(userFile, "%d;", user->detakJantung);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->saturasiOksigen != 0.0f) {
            fprintf(userFile, "%.1f;", user->saturasiOksigen);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->kadarGulaDarah != 0) {
            fprintf(userFile, "%d;", user->kadarGulaDarah);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->beratBadan != 0.0f) {
            fprintf(userFile, "%.1f;", user->beratBadan);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->tinggiBadan != 0) {
            fprintf(userFile, "%d;", user->tinggiBadan);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->kadarKolestrol != 0) {
            fprintf(userFile, "%d;", user->kadarKolestrol);
        } else {
            fprintf(userFile, ";");
        }
        
        if (user->trombosit != 0) {
            fprintf(userFile, "%d", user->trombosit);
        }
        
        fprintf(userFile, "\n");
    }

    fclose(userFile);
}

void save_disease_data(const char *folderName) {
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/penyakit.csv", folderName);

    FILE *diseaseFile = fopen(path, "w");
    if (!diseaseFile) {
        perror("Failed to open penyakit.csv for writing");
        return;
    }

    // Write CSV header
    fprintf(diseaseFile, "id;nama_penyakit;suhu_tubuh_min;suhu_tubuh_max;tekanan_darah_sistolik_min;tekanan_darah_sistolik_max;tekanan_darah_diastolik_min;tekanan_darah_diastolik_max;detak_jantung_min;detak_jantung_max;saturasi_oksigen_min;saturasi_oksigen_max;kadar_gula_darah_min;kadar_gula_darah_max;berat_badan_min;berat_badan_max;tinggi_badan_min;tinggi_badan_max;kadar_kolesterol_min;kadar_kolesterol_max;trombosit_min;trombosit_max\n");

    // Write disease data
    for (int i = 0; i < diseaseList.nEff; i++) {
        Disease *d = &diseaseList.buffer[i];
        
        fprintf(diseaseFile, "%d;%s;%.1f;%.1f;%d;%d;%d;%d;%d;%d;%.1f;%.1f;%d;%d;%.1f;%.1f;%d;%d;%d;%d;%d;%d\n",
                d->id, d->nama_penyakit,
                d->suhu_tubuh_min, d->suhu_tubuh_max,
                d->tekanan_darah_sistolik_min, d->tekanan_darah_sistolik_max,
                d->tekanan_darah_diastolik_min, d->tekanan_darah_diastolik_max,
                d->detak_jantung_min, d->detak_jantung_max,
                d->saturasi_oksigen_min, d->saturasi_oksigen_max,
                d->kadar_gula_darah_min, d->kadar_gula_darah_max,
                d->berat_badan_min, d->berat_badan_max,
                d->tinggi_badan_min, d->tinggi_badan_max,
                d->kadar_kolesterol_min, d->kadar_kolesterol_max,
                d->trombosit_min, d->trombosit_max);
    }

    fclose(diseaseFile);
}

void save_medicine_data(const char *folderName) {
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/obat.csv", folderName);

    FILE *medicineFile = fopen(path, "w");
    if (!medicineFile) {
        perror("Failed to open obat.csv for writing");
        return;
    }

    // Write CSV header
    fprintf(medicineFile, "obat_id;nama_obat\n");

    // Write medicine data
    for (int i = 0; i < medicineList.medicineCount; i++) {
        Medicine *m = &medicineList.buffer[i];
        fprintf(medicineFile, "%d;%s\n", m->medicineID, m->medicineName);
    }

    fclose(medicineFile);
}

void save_medicine_disease_map(const char *folderName) {
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/obat_penyakit.csv", folderName);

    FILE *medicineToDiseaseFile = fopen(path, "w");
    if (!medicineToDiseaseFile) {
        perror("Failed to open obat_penyakit.csv for writing");
        return;
    }

    // Write CSV header
    fprintf(medicineToDiseaseFile, "obat_id;penyakit_id;urutan_minum\n");

    for (int diseaseID = 1; diseaseID <= MAX_DISEASE; diseaseID++) {
        int entryIdx = diseaseID - 1;
        DiseaseMedicineMapEntry *entry = &diseaseToMedicineMap.entries[entryIdx];
        
        // Skip empty entries if needed
        if (entry->medicineCount == 0) {
            // printf("0 ");
            continue;
        }

        for (int order = 0; order < entry->medicineCount; order++) {
            fprintf(medicineToDiseaseFile, "%d;%d;%d\n", 
                entry->orderedByDrinkingOrderMedicineIDs[order],   
                diseaseID, 
                order + 1);
        }
    }
    fclose(medicineToDiseaseFile);
}

void save_data() {

    // initial condition: folder data in the root is exist in the first place (because it is used as the parent folder of the initial data)
    
    printf("\n");

    // Taking the folderName input
    char folderName[MAX_STRING];
    printf("Masukkan nama folder: ");
    scanf("%s", folderName); //  assumption: There won't be any folder name separated with a space, only character except space.

    printf("\nSaving...\n\n");

    // folderName validation
    if(!is_folder_exists(folderName)){
        // folderName does not exist

        // create the folder first
        create_new_folder(folderName);

        printf("Membuat folder data/%s...\n", folderName);
    }
    
    // the folder existence are ensured

    // Save all data files
    save_hospital_config(folderName);
    save_user_data(folderName);
    save_disease_data(folderName);
    save_medicine_data(folderName);
    save_medicine_disease_map(folderName);
    
    printf("Berhasil menyimpan data di folder data/%s!\n", folderName);
}