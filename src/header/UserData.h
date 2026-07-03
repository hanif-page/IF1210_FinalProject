
#ifndef USER_DATA_H
#define USER_DATA_H

#include <boolean.h>

// is there any recommendation max size from the tim Tubes?
#define MAX_LINE_LENGTH 2048
#define MAX_FIELDS 30  // Adjust based on the number of columns in CSV
#define MAX_STRING 250

typedef struct {
    int id;
    char username[MAX_STRING];
    char password[MAX_STRING];
    char role[MAX_STRING];
    char riwayatPenyakit[MAX_STRING];
    float suhuTubuh;
    int tekananDarahSistolik; 
    int tekananDarahDiastolik;
    int detakJantung;
    float saturasiOksigen;
    int kadarGulaDarah;
    float beratBadan;
    int tinggiBadan;
    int kadarKolestrol;
    // int kadarKolestrolLDL;
    int trombosit;
    boolean isInQueue;
    boolean isDiagnosed;
    boolean isGotMedicine;
    // maybe add more properties like inventory (a stack), and consumedMedicine (a stack), or other...
} UserData;


UserData create_user(int id, const char* username, const char* password, const char* role);

void simple_print_user_data(const UserData* user);

UserData get_user_by_id(int id);

UserData* get_pUser_by_id(int id);

UserData get_user_by_username(char username[MAX_STRING]);

int is_doctor_assigned(int doctorID, char *assignedRoomCode);

void print_user_data(UserData *user);

void change_password(UserData* user, const char* newPassword);

// void printUserData(const UserData* user);

int is_pasien(const UserData* user);

int is_dokter(const UserData* user);

// int checkCredentials(const UserData* user, const char* username, const char* password);

// int isSameUser(const UserData* u1, const UserData* u2);

// int isValidRole(const UserData* user);

#endif
