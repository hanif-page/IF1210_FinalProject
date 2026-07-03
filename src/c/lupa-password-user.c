#include <stdio.h>
#include <string.h>
#include <lupa-password-user.h>
#include <userData.h>
#include <global-var.h>


void runLengthEncode(const char* input, char* output) {
    int i = 0, count = 1;
    char buffer[20];
    output[0] = '\0'; 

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

void lupa_password() {
    char username[MAX_STRING];
    char kodeUnikInput[MAX_STRING];
    char kodeUnikAsli[MAX_STRING];

    print_forgot_logo();

    printf(">>> LUPA_PASSWORD\n");
    printf("Username: ");
    scanf("%s", username);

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
        printf("Username tidak terdaftar!\n");
        return;
    }

    runLengthEncode(username, kodeUnikAsli);

    if (strcmp(kodeUnikInput, kodeUnikAsli) != 0) {
        printf("Kode unik salah!\n");
        return;
    }

    char newPassword[MAX_STRING];
    print_hello_logo();
    printf("Halo %s, silakan daftarkan ulang password anda!\n", userList.buffer[found].username);
    printf("Password Baru: ");
    scanf("%s", newPassword);

    change_password(&userList.buffer[found], newPassword);

    // Simulasikan login: set currentUser
    currentUser = userList.buffer[found];

    printf(">>> LOGIN\n");
    printf("Username: %s\n", currentUser.username);
    printf("Password: %s\n", newPassword);

    if (is_dokter(&currentUser)) {
        printf("Selamat pagi Dokter %s!\n", currentUser.username);
        print_hello_logo();
    } else if (is_pasien(&currentUser)) {
        printf("Selamat pagi Pasien %s!\n", currentUser.username);
        print_hello_logo();
    } else {
        printf("Selamat pagi Manager %s!\n", currentUser.username);
        print_hello_logo();
    }
}
