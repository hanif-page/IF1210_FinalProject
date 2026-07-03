#include <stdio.h>
#include <string.h>
#include <reset-password-user.h>
#include <UserData.h>
#include <global-var.h>

// Fungsi Run-Length Encoding
void run_length_encode(const char* input, char* output) {
    int i = 0, count = 1;
    char buffer[20];
    output[0] = '\0'; // pastikan output kosong

    while (input[i]) {
        while (input[i] == input[i + 1]) {
            count++;
            i++;
        }
        if (count > 1) {
            sprintf(buffer, "%d%c", count, input[i]);
        } else {
            sprintf(buffer, "%c", input[i]);
        }
        strcat(output, buffer);
        count = 1;
        i++;
    }
}

void reset_password() {
    char username[MAX_STRING];
    char kodeUnikInput[MAX_STRING];
    char kodeUnikAsli[MAX_STRING];

    // printf(">>> reset_password\n");
    printf("Username: ");
    scanf("%s", username);

    if(strcmp(username, currentUser.username) != 0){
        printf("\nAnda tidak dapat melakukan perubahan password untuk akun lain!\n");
        return;
    }

    int found = -1;
    for (int i = 0; i < userList.nEff; i++) {
        if (strcmp(userList.buffer[i].username, username) == 0) {
            found = i;
            break;
        }
    }

    printf("Kode Unik: ");
    scanf("%s", kodeUnikInput);

    if (found == -1) {
        printf("\nUsername tidak terdaftar!\n");
        return;
    }

    run_length_encode(username, kodeUnikAsli);

    if (strcmp(kodeUnikInput, kodeUnikAsli) != 0) {
        printf("\nKode unik salah!\n");
        return;
    }

    char newPassword[MAX_STRING];

    char currentRole[MAX_STRING];

    if(strcmp(userList.buffer[found].role, "manager") == 0) strcpy(currentRole, " Manager");
    else if(strcmp(userList.buffer[found].role, "dokter") == 0) strcpy(currentRole, " Dokter");
    else if(strcmp(userList.buffer[found].role, "pasien") == 0) strcpy(currentRole, "");

    printf("\nHalo%s %s, silakan daftarkan ulang password anda!\n", currentRole, userList.buffer[found].username);
    printf("Password Baru: ");
    scanf("%s", newPassword);

    change_password(&userList.buffer[found], newPassword);

    // Logged out from the previous account
    currentUser = create_user(-1, "", "", "unknown");
}