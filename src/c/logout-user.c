#include <global-var.h>
#include <get-input.h>
#include <UserData.h>

void logout_user()
{
    if (strcmp(currentUser.role, "unknown") != 0) {
        printf("\nSampai jumpa!\n");
        print_goodbye_logo();
        // memset(&currentUser, 0, sizeof(currentUser)); // Clear data login
        currentUser = create_user(-1, "", "", "unknown"); // resetting logged data
    } else {
        printf("\nLogout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
        print_wrong_logo();
    }
}