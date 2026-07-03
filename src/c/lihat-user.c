
#include <global-var.h>
#include <UserData.h>
#include <lihat-user.h>
#include <cari-user.h>
#include <string.h>
#include <stdlib.h>

void print_all_users_table_header() {
    printf("ID  |       Nama       |  Role   |      Penyakit    \n"); 
    printf("----|------------------|---------|------------------\n");
}

void print_all_users_result(UserData user) {
    printf("%-3d | %-16s | %-7s | %-16s\n", 
           user.id, user.username, user.role, 
           strcmp(user.role, "pasien") == 0 ? user.riwayatPenyakit : "-");
}

void print_doctor_result(UserData doctor) {
    printf("%-3d | %-16s\n", doctor.id, doctor.username);
}

void view_all_users() {
    int sort_choice, order_choice;
    
    do {
        print_two_eyes();
        printf("Urutkan berdasarkan?\n");
        printf("1. ID\n");
        printf("2. Nama\n");
        printf(">>> Pilihan: ");
        scanf("%d", &sort_choice);
        
        if (sort_choice != 1 && sort_choice != 2) {
            printf("Pilihan tidak valid! Masukkan 1 atau 2.\n");
        }
    } while (sort_choice != 1 && sort_choice != 2);
    
    do {
        print_two_eyes();
        printf("\nUrutan sort?\n");
        printf("1. ASC (A-Z)\n");
        printf("2. DESC (Z-A)\n");
        printf(">>> Pilihan: ");
        scanf("%d", &order_choice);
        
        if (order_choice != 1 && order_choice != 2) {
            printf("Pilihan tidak valid! Masukkan 1 atau 2.\n");
        }
    } while (order_choice != 1 && order_choice != 2);
    
    // Create a copy of the user list to sort
    UserData* sortedUsers = malloc(userList.nEff * sizeof(UserData));
    if (sortedUsers == NULL) {
        printf("Error: Memory allocation failed\n");
        return;
    }
    
    memcpy(sortedUsers, userList.buffer, userList.nEff * sizeof(UserData));
    
    // Sort the users
    if (sort_choice == 1) {
        if (order_choice == 1) {
            // qsort(sortedUsers, userList.nEff, sizeof(UserData), compare_by_id_asc);
            sequential_sort(sortedUsers, userList.nEff, compare_by_id_asc);
            printf("\nMenampilkan semua pengguna dengan ID terurut ascending...\n");
        } else {
            // qsort(sortedUsers, userList.nEff, sizeof(UserData), compare_by_id_desc);
            sequential_sort(sortedUsers, userList.nEff, compare_by_id_desc);
            printf("\nMenampilkan semua pengguna dengan ID terurut descending...\n");
        }
    } else {
        if (order_choice == 1) {
            // qsort(sortedUsers, userList.nEff, sizeof(UserData), compare_by_name_asc);
            sequential_sort(sortedUsers, userList.nEff, compare_by_name_asc);
            printf("\nMenampilkan semua pengguna dengan nama terurut ascending...\n");
        } else {
            // qsort(sortedUsers, userList.nEff, sizeof(UserData), compare_by_name_desc);
            sequential_sort(sortedUsers, userList.nEff, compare_by_name_desc);
            printf("\nMenampilkan semua pengguna dengan nama terurut descending...\n");
        }
    }
    
    print_all_users_table_header();
    for (int i = 0; i < userList.nEff; i++) {
        print_all_users_result(sortedUsers[i]);
    }
    
    free(sortedUsers);
}

void view_patients() {
    print_two_eyes();
    printf("Urutkan berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf(">>> Pilihan: ");
    
    int sort_choice;
    scanf("%d", &sort_choice);
    
    printf("\nUrutan sort?\n");
    printf("1. ASC (A-Z)\n");
    printf("2. DESC (Z-A)\n");
    printf(">>> Pilihan: ");
    
    int order_choice;
    scanf("%d", &order_choice);
    
   
    int patientCount = 0;
    for (int i = 0; i < userList.nEff; i++) {
        if (strcmp(userList.buffer[i].role, "pasien") == 0) {
            patientCount++;
        }
    }
    
    if (patientCount == 0) {
        printf("\nTidak ada pasien terdaftar!\n");
        return;
    }
    

    UserData* patients = malloc(patientCount * sizeof(UserData));
    if (patients == NULL) {
        printf("Error: Memory allocation failed\n");
        return;
    }
    
 
    int index = 0;
    for (int i = 0; i < userList.nEff; i++) {
        if (strcmp(userList.buffer[i].role, "pasien") == 0) {
            patients[index++] = userList.buffer[i];
        }
    }

    if (sort_choice == 1) {
        if (order_choice == 1) {
            sequential_sort(patients, patientCount, compare_by_id_asc);
            printf("\nMenampilkan pasien dengan ID terurut ascending...\n");
        } else {
            sequential_sort(patients, patientCount, compare_by_id_desc);
            printf("\nMenampilkan pasien dengan ID terurut descending...\n");
        }
    } else {
        if (order_choice == 1) {
            sequential_sort(patients, patientCount, compare_by_name_asc);
            printf("\nMenampilkan pasien dengan nama terurut ascending...\n");
        } else {
            sequential_sort(patients, patientCount, compare_by_name_desc);
            printf("\nMenampilkan pasien dengan nama terurut descending...\n");
        }
    }
    
    print_patient_table_header();
    for (int i = 0; i < patientCount; i++) {
        print_patient_result(patients[i]);
    }
    
    free(patients);
}

void view_doctors() {
    print_two_eyes();
    printf("Urutkan berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf(">>> Pilihan: ");
    
    int sort_choice;
    scanf("%d", &sort_choice);
    
    printf("\nUrutan sort?\n");
    printf("1. ASC (A-Z)\n");
    printf("2. DESC (Z-A)\n");
    printf(">>> Pilihan: ");
    
    int order_choice;
    scanf("%d", &order_choice);
    

    int doctorCount = 0;
    for (int i = 0; i < userList.nEff; i++) {
        if (strcmp(userList.buffer[i].role, "dokter") == 0) {
            doctorCount++;
        }
    }
    
    if (doctorCount == 0) {
        printf("\nTidak ada dokter terdaftar!\n");
        return;
    }
    
 
    UserData* doctors = malloc(doctorCount * sizeof(UserData));
    if (doctors == NULL) {
        printf("Error: Memory allocation failed\n");
        return;
    }
    
 
    int index = 0;
    for (int i = 0; i < userList.nEff; i++) {
        if (strcmp(userList.buffer[i].role, "dokter") == 0) {
            doctors[index++] = userList.buffer[i];
        }
    }
    

        if (sort_choice == 1) {
            if (order_choice == 1) {
                sequential_sort(doctors, doctorCount, compare_by_id_asc);
                printf("\nMenampilkan dokter dengan ID terurut ascending...\n");
            } else {
                sequential_sort(doctors, doctorCount, compare_by_id_desc);
                printf("\nMenampilkan dokter dengan ID terurut descending...\n");
            }
        } else {
            if (order_choice == 1) {
                sequential_sort(doctors, doctorCount, compare_by_name_asc);
                printf("\nMenampilkan dokter dengan nama terurut ascending...\n");
            } else {
                sequential_sort(doctors, doctorCount, compare_by_name_desc);
                printf("\nMenampilkan dokter dengan nama terurut descending...\n");
            }
    }
    
    print_doctor_table_header();
    for (int i = 0; i < doctorCount; i++) {
        print_doctor_result(doctors[i]);
    }
    
    free(doctors);
}