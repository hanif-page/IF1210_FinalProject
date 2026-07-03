#include <global-var.h>
#include <get-input.h>
#include <UserData.h>
#include <password-cipher.h>

char toLower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

int strCaseCmp(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        char c1 = toLower(*s1);
        char c2 = toLower(*s2);
        
        if (c1 != c2) {
            return c1 - c2;
        }
        
        s1++;
        s2++;
    }
    return toLower(*s1) - toLower(*s2);
}

void login_user()
{


    char username[MAX_STRING];
    char password[MAX_STRING];

    printf("\nUsername: ");
    scanf("%s", &username);
    printf("Password: ");
    scanf("%s", &password);

    printf("\n");

    int isUsernameFound = 0;
    for (int i = 0; i < userList.nEff; i++) {
        if(strCaseCmp(userList.buffer[i].username, username) == 0)
        {
            isUsernameFound = 1;
           
            // if(strcmp(userList.buffer[i].password, password) == 0){
            if(is_password_matched(password, userList.buffer[i].password, SHIFT_NUMBER)){

                currentUser.id = userList.buffer[i].id;
                strcpy(currentUser.username, userList.buffer[i].username);
                strcpy(currentUser.password, userList.buffer[i].password);
                strcpy(currentUser.role, userList.buffer[i].role);
                currentUser.isInQueue = userList.buffer[i].isInQueue;
                currentUser.trombosit = userList.buffer[i].trombosit;
                currentUser.suhuTubuh = userList.buffer[i].suhuTubuh;
                currentUser.tekananDarahSistolik = userList.buffer[i].tekananDarahSistolik;
                currentUser.tekananDarahDiastolik = userList.buffer[i].tekananDarahDiastolik;
                currentUser.detakJantung = userList.buffer[i].detakJantung;
                currentUser.saturasiOksigen = userList.buffer[i].saturasiOksigen;
                currentUser.kadarGulaDarah = userList.buffer[i].kadarGulaDarah;
                currentUser.beratBadan = userList.buffer[i].beratBadan;
                currentUser.tinggiBadan = userList.buffer[i].tinggiBadan;
                currentUser.kadarKolestrol = userList.buffer[i].kadarKolestrol;
                currentUser.trombosit = userList.buffer[i].trombosit;

                if (strcmp(userList.buffer[i].role, "manager") == 0) {
                    printf("Selamat pagi Manager %s!\n", userList.buffer[i].username);
                    print_hello_logo();
                } 
                else if (strcmp(userList.buffer[i].role, "dokter") == 0) {
                    printf("Selamat pagi Dokter %s!\n", userList.buffer[i].username);
                    print_hello_logo();
                } 
                else if (strcmp(userList.buffer[i].role, "pasien") == 0) {
                    printf("Selamat pagi %s! Ada keluhan apa ?\n", userList.buffer[i].username);
                    print_hello_logo();
                }
            }
            else{
                printf("Username atau password salah untuk pengguna yang bernama %s!\n", username);
                print_wrong_logo();
            }
        }
    }

    if (!isUsernameFound) {
        printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s!\n", username);
        print_wrong_logo();
    }
}