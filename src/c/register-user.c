#include <global-var.h>
#include <UserData.h>
#include <register-user.h>
#include <Set.h>

void register_user()
{
    // assume the csv data have successfully loaded

    char username[MAX_STRING];
    char password[MAX_STRING];

    printf("\nUsername: ");
    scanf("%s", &username);
    printf("Password: ");
    scanf("%s", &password);

    printf("\n");

    if(is_item_set_contains(&patientSet, username)){
        printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username);
        return;
    }
    // the username is unique to the current patient set
    else if(is_item_set_contains(&doctorSet, username)){
        printf("Registrasi gagal! Dokter dengan nama %s sudah terdaftar.\n", username);
        return;
    }
    else if(is_item_set_contains(&managerSet, username)){
        printf("Registrasi gagal! Manager dengan nama %s sudah terdaftar.\n", username);
        return;
    }
    // the filled username is unique to all the sets.

    // appending to userList
    int currentHighestUserID = get_highest_user_id();
    UserData newUser = create_user(++currentHighestUserID, username, password, "pasien");
    userList.buffer[userList.nEff++] = newUser;

    // appending to the set of patient
    item_set_add(&patientSet, username);

    printf("Pasien %s berhasil ditambahkan!", username);

    printf("\n");

    print_hello_logo();

    // debugging code
    // print_item_set(&patientSet);
    // printf("%s", userList.buffer[userList.nEff].username);
}