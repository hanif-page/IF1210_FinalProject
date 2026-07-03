
#include <stdio.h>
#include <string.h>
#include <UserData.h>
#include <global-var.h>
#include <password-cipher.h>

UserData create_user(int id, const char* username, const char* password, const char* role) {
    UserData user;
    user.id = id;
    strncpy(user.username, username, MAX_STRING);

    char *encrypted = encrypt_password(password, SHIFT_NUMBER); // using the caesar sipher encrypting algorithm
    if(encrypted != NULL){
        strncpy(user.password, encrypted, MAX_STRING);
        user.password[MAX_STRING-1] = '\0';
    }
    else{
        printf("Failed at encrypting password\n");
    }
    free(encrypted);
    // strncpy(user.password, encrypt_password(password, SHIFT_NUMBER), MAX_STRING); 
    strncpy(user.role, role, MAX_STRING);
    strncpy(user.riwayatPenyakit, "", MAX_STRING);
    user.suhuTubuh = 0.0f;
    user.tekananDarahSistolik = 0;
    user.tekananDarahDiastolik = 0;
    user.detakJantung = 0;
    user.saturasiOksigen = 0.0f;
    user.kadarGulaDarah = 0;
    user.beratBadan = 0.0f;
    user.tinggiBadan = 0;
    user.kadarKolestrol = 0;
    user.trombosit = 0;
    user.isInQueue = false;
    user.isDiagnosed = false;
    user.isGotMedicine = false;
    return user;
}

void simple_print_user_data(const UserData* user) {
    printf("ID: %d\n", user->id);
    printf("Username: %s\n", user->username);
    printf("Role: %s\n", user->role);
}

UserData get_user_by_id(int id){
    for(int i = 0; i < userList.nEff; i++){
        if(userList.buffer[i].id == id){
            return userList.buffer[i];
        }
    }
    return create_user(0, "", "", "unknown");
}

UserData* get_pUser_by_id(int id){
    for(int i = 0; i < userList.nEff; i++){
        if(userList.buffer[i].id == id){
            return &userList.buffer[i];
        }
    }
    return NULL;
}

UserData get_user_by_username(char username[MAX_STRING]){
    for(int i = 0; i < userList.nEff; i++){
        if(strcmp(username, userList.buffer[i].username) == 0){
            return userList.buffer[i];
        }
    }
    return create_user(0, "", "", "unknown");
}

int is_doctor_assigned(int doctorID, char *assignedRoomCode){
    if(!assignedRoomCode) return false;

    for (int i = 0; i < hospital.rows * hospital.cols; i++) {

        int row = i / hospital.cols;
        int col = i % hospital.cols;

        Room *room = get_hospital_room(&hospital, row, col);
        if(room && room->doctorID == doctorID){
            convert_row_col_to_room_code(row, col, assignedRoomCode);

            return true; // the assigned doctor have been assigned in other room
        }
    }
    return false; // otherwise, return false
}

void change_password(UserData* user, const char* newPassword) {
    char *encrypted = encrypt_password(newPassword, SHIFT_NUMBER);
    if(encrypted != NULL){
        strncpy(user->password, encrypted, MAX_STRING);
        user->password[MAX_STRING-1] = '\0';
    }
    else{
        printf("Failed at encrypting password\n");
    }
    free(encrypted);
}

void print_user_data(UserData *user) {
    printf("ID: %d\n", user->id);
    printf("Username: %s\n", user->username);
    printf("Role: %s\n", user->role);
    printf("Riwayat Penyakit: %s\n", user->riwayatPenyakit);
    printf("Suhu Tubuh: %.1f\n", user->suhuTubuh);
    printf("Tekanan Darah: %d/%d\n", user->tekananDarahSistolik, user->tekananDarahDiastolik);
    printf("Detak Jantung: %d\n", user->detakJantung);
    printf("Saturasi Oksigen: %.1f\n", user->saturasiOksigen);
    printf("Kadar Gula Darah: %d\n", user->kadarGulaDarah);
    printf("Berat Badan: %.1f\n", user->beratBadan);
    printf("Tinggi Badan: %d\n", user->tinggiBadan);
    printf("Kadar Kolesterol: %d\n", user->kadarKolestrol);
    // printf("Kadar Kolesterol LDL: %d\n", user->kadarKolestrolLDL);
    printf("Trombosit: %d\n", user->trombosit);
    printf("----------------------------\n");
}

 int is_pasien(const UserData* user) {
    return strcmp(user->role, "pasien") == 0;
 }

 int is_dokter(const UserData* user) {
     return strcmp(user->role, "dokter") == 0;
 }

// int checkCredentials(const UserData* user, const char* username, const char* password) {
//     return strcmp(user->username, username) == 0 && strcmp(user->password, password) == 0;
// }

// void change_password(UserData* user, const char* newPassword) {
//     strncpy(user->password, newPassword, MAX_STRING);
// }

// int isSameUser(const UserData* u1, const UserData* u2) {
//     return u1->id == u2->id;
// }

// int isValidRole(const UserData* user) {
//     return strcmp(user->role, "pasien") == 0 || strcmp(user->role, "dokter") == 0;
// }
