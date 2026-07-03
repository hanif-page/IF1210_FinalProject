#include <global-var.h>
#include <UserData.h>
#include <register-doctor.h>
#include <Set.h>

void register_doctor()
{
    // assume the csv data have successfully loaded

    print_two_health_plus();

    char username[MAX_STRING];
    char password[MAX_STRING];

    printf("\nUsername: ");
    scanf("%s", &username);
    printf("Password: ");
    scanf("%s", &password);

    printf("\n");

    if(is_item_set_contains(&patientSet, username)){
        printf("Sudah ada Pasien bernama %s!\n", username);
        return;
    }
    // the username is unique to the current patient set
    else if(is_item_set_contains(&doctorSet, username)){
        printf("Sudah ada Dokter bernama %s!\n", username);
        return;
    }
    else if(is_item_set_contains(&managerSet, username)){
        printf("Sudah ada Manager bernama %s!\n", username);
        return;
    }
    // the filled username is unique to all the sets.

    // appending to userList
    int currentHighestUserID = get_highest_user_id();
    UserData newUser = create_user(++currentHighestUserID, username, password, "dokter");
    userList.buffer[userList.nEff++] = newUser;

    // appending to the set of patient
    item_set_add(&doctorSet, username);

    printf("Dokter %s berhasil ditambahkan!", username);

    printf("\n");
}

void assign_doctor() {
    char username[MAX_STRING];
    char roomCode[3];  // For "A1" style codes + null terminator
    char foundRoomCode[3];  // Buffer for found room codes

    print_two_health_plus();
    printf("\nUsername: ");
    scanf("%s", username);  // Removed &
    printf("Ruangan: ");
    scanf("%2s", roomCode);  // Limit to 2 chars + null terminator
    roomCode[2] = '\0';  // Ensure null termination

    printf("\n");

    UserData doctor = get_user_by_username(username);
    if (doctor.id == 0) {
        printf("Dokter tidak ditemukan!\n");
        return;
    }

    Room *assignedRoom = get_hospital_room_by_code(&hospital, roomCode);
    if (!assignedRoom) {
        printf("Ruangan tidak valid!\n");
        return;
    }

    // Check if doctor is already assigned elsewhere
    if (is_doctor_assigned(doctor.id, foundRoomCode)) {
        if (assignedRoom->doctorID != 0) {
            // Case 1: Doctor assigned elsewhere AND room has another doctor
            UserData otherDoctor = get_user_by_id(assignedRoom->doctorID);
            printf("Dokter %s sudah menempati ruangan %s!\n", username, foundRoomCode);
            printf("Ruangan %s juga sudah ditempati dokter %s!\n", roomCode, otherDoctor.username);
        } else {
            // Case 2: Doctor assigned elsewhere but new room is empty
            printf("Dokter %s sudah diassign ke ruangan %s!\n", username, foundRoomCode);
        }
    }
    else if (assignedRoom->doctorID != 0) {
        // Case 3: Room has another doctor but input doctor isn't assigned elsewhere
        UserData otherDoctor = get_user_by_id(assignedRoom->doctorID);
        printf("Dokter %s sudah menempati ruangan %s!\n", otherDoctor.username, roomCode);
        printf("Silahkan cari ruangan lain untuk dokter %s.\n", username);
    }
    else {
        // Case 4: Success - assign doctor to room
        assignedRoom->doctorID = doctor.id;
        printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, roomCode);
    }
}