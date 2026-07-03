#include <UserData.h>
#include <global-var.h>
#include <Matrix.h>
#include <Room.h>
#include <queue.h>

void daftar_checkup() {
    print_list_logo();
    // char nama[250];
    // printf("Masukkan nama pasien: ");
    // scanf(" %[^\n]", nama);

    // Buat data baru
    
    // strcpy(baru->Pasien* baru = (UserData*)malloc(sizeof(UserData));nama, nama);

    if(currentUser.isInQueue == true){
        printf("\nAnda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    // currentUser.isInQueue = false
    printf("\n");
    printf("Masukkan data check-up Anda:\n");

    printf("Suhu Tubuh (Celcius): "); scanf("%f", &currentUser.suhuTubuh);
    while (currentUser.suhuTubuh < 0){
        printf("Suhu Tubuh harus berupa angka positif!\n");
        printf("Suhu Tubuh (Celcius): "); scanf("%f", &currentUser.suhuTubuh);
    }
    printf("Tekanan Darah (contoh 120 80): "); scanf("%d %d", &currentUser.tekananDarahSistolik, &currentUser.tekananDarahDiastolik);
    while (currentUser.tekananDarahSistolik < 0 || currentUser.tekananDarahDiastolik < 0){
        printf("Tekanan Darah harus berupa angka positif!\n");
        printf("Tekanan Darah (contoh 120 80): "); scanf("%d %d", &currentUser.tekananDarahSistolik, &currentUser.tekananDarahDiastolik);
    }
    printf("Detak Jantung (bpm): "); scanf("%d", &currentUser.detakJantung);
    while (currentUser.detakJantung < 0){
        printf("Detak Jantung harus berupa angka positif!\n");
        printf("Detak Jantung (bpm): "); scanf("%d", &currentUser.detakJantung); 
    }
    printf("Saturasi Oksigen (%%): "); scanf("%f", &currentUser.saturasiOksigen);
     while (currentUser.saturasiOksigen < 0){
        printf("Saturasi Oksigen harus berupa angka positif!\n");
        printf("Saturasi Oksigen: "); scanf("%d", &currentUser.saturasiOksigen); 
    }
    printf("Kadar Gula Darah (mg/dL): "); scanf("%d", &currentUser.kadarGulaDarah);
    while (currentUser.kadarGulaDarah < 0){
        printf("Kadar Gula Darah harus berupa angka positif!\n");
        printf("Kadar Gula Darah (mg/dl): "); scanf("%d", &currentUser.kadarGulaDarah); 
    }
    printf("Berat Badan (kg): "); scanf("%f", &currentUser.beratBadan);
     while (currentUser.beratBadan < 0){
        printf("Berat Badan harus berupa angka positif!\n");
        printf("Berat Badan (kg): "); scanf("%f", &currentUser.beratBadan); 
    }
    printf("Tinggi Badan (cm): "); scanf("%d", &currentUser.tinggiBadan);
     while (currentUser.tinggiBadan < 0){
        printf("Tinggi Badan harus berupa angka positif!\n");
        printf("Tinggi Badan (cm): "); scanf("%d", &currentUser.tinggiBadan); 
    }
    printf("Kadar Kolesterol (mg/dL): "); scanf("%d", &currentUser.kadarKolestrol);
     while (currentUser.detakJantung < 0){
        printf("Kadar Kolestrol harus berupa angka positif!\n");
        printf("Kadar Kolesterol (mg/dl): "); scanf("%d", &currentUser.kadarKolestrol); 
    }
    printf("Trombosit (ribu/µL): "); scanf("%d", &currentUser.trombosit);
     while (currentUser.trombosit < 0){
        printf("Trombosit harus berupa angka positif!\n");
        printf("Trombosit (ribu/µL): "); scanf("%d", &currentUser.trombosit); 
    }
    currentUser.trombosit = currentUser.trombosit / 1000; // 175000 => 175

    UserData* pUser = get_pUser_by_id(currentUser.id);
    if(pUser == NULL){
        printf("Error: Pasien tidak ditemukan!\n");
        return;
    }

    // Salin semua data vital ke user yang ada di userList
    pUser->suhuTubuh = currentUser.suhuTubuh;
    pUser->tekananDarahSistolik = currentUser.tekananDarahSistolik;
    pUser->tekananDarahDiastolik = currentUser.tekananDarahDiastolik;
    pUser->detakJantung = currentUser.detakJantung;
    pUser->saturasiOksigen = currentUser.saturasiOksigen;
    pUser->kadarGulaDarah = currentUser.kadarGulaDarah;
    pUser->beratBadan = currentUser.beratBadan;
    pUser->tinggiBadan = currentUser.tinggiBadan;
    pUser->kadarKolestrol = currentUser.kadarKolestrol;
    pUser->trombosit = currentUser.trombosit;
    pUser->trombosit = currentUser.trombosit;
    // printf("DEBUG: Copied trombosit = %d\n", pUser->trombosit);  // Check if persisted
    pUser->isInQueue = true;

    // Daftar dokter
    int doctorIDs[MAX_ROOM];
    char roomCodes[MAX_ROOM][3];
    int doctorCount = 0;

    printf("\nBerikut data dokter yang tersedia:\n");

    for (int i = 0; i < hospital.rooms->rows; i++) {
        for (int j = 0; j < hospital.rooms->cols; j++) {
            if (!hospital.rooms->data[i]) continue;

            Room* room = &hospital.rooms->data[i][j];
            if (room->doctorID != 0 && !is_queue_full(room)) {
                char kodeRuangan[3];
                convert_row_col_to_room_code(i, j, kodeRuangan);
                strcpy(roomCodes[doctorCount], kodeRuangan);
                doctorIDs[doctorCount] = room->doctorID;

                UserData dokter = get_user_by_id(room->doctorID);
                int queueLen = get_queue_length(&room->patientQueueIDs);

                printf("%d. Dr. %s - Spesialisasi Umum - Ruangan %s (Antrian %d orang)\n",
                       doctorCount + 1, dokter.username, kodeRuangan, queueLen);

                doctorCount++;
            }
        }
    }

    if (doctorCount == 0) {
        printf("Tidak ada dokter tersedia saat ini.\n");
        return;
    }

    int pilihan;
    printf("\nPilih dokter (1-%d): ", doctorCount);
    scanf("%d", &pilihan);
    while (pilihan < 1 || pilihan > doctorCount) {
        printf("Pilihan tidak valid. Pilih dokter (1-%d): ", doctorCount);
        scanf("%d", &pilihan);
    }

    Room* room = get_hospital_room_by_doctorID(&hospital, doctorIDs[pilihan - 1]);

    // Cek dan masukkan pasien ke antrian
    if (!is_queue_inside_full(room)) {
        enqueue(&room->patientIDs, currentUser.id);
        currentUser.isInQueue = true;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda langsung masuk ke ruangan dokter!\n");
    } else {
        enqueue(&room->patientQueueIDs, currentUser.id);
        currentUser.isInQueue = true;
        int posisi = get_queue_length(&room->patientQueueIDs);
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian Dr. %s di ruangan %s.\n",
               get_user_by_id(room->doctorID).username, roomCodes[pilihan - 1]);
        printf("Posisi antrian Anda: %d\n", posisi);
    }

    // Sinkronisasi lagi status isInQueue (pastikan tersimpan)
    if (pUser != NULL) {
        *pUser = currentUser;
    }
}
