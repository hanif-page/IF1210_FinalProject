// search-user.c
#include <global-var.h>
#include <UserData.h>
#include <cari-user.h>
#include <string.h>
#include <stdlib.h>
#include <Set.h>
#include <lihat-user.h>

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void get_string_input(const char *prompt, char *output, int max_len) {
    printf("%s", prompt);

    if (fgets(output, max_len, stdin)) {
        size_t len = strlen(output);
        if (len > 0 && output[len - 1] == '\n') {
            output[len - 1] = '\0';  // Hapus newline
        }
    } else {
        output[0] = '\0';
        clear_input_buffer();
    }
}

int get_int_input(const char *prompt, int min, int max) {
    char buffer[100];
    int value;
    
    while (1) {
        printf("%s", prompt);
        
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            clear_input_buffer();
            continue;
        }
        
        if (sscanf(buffer, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        
        printf("Input harus berupa angka antara %d dan %d!\n", min, max);
    }
}

int get_int_input_in_range(const char *prompt, int min, int max) {
    char buffer[MAX_STRING];
    int value;

    while (1) {
        printf("%s", prompt);

        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("Terjadi kesalahan input. Coba lagi.\n");
            clear_input_buffer();  
            continue;
        }

        if (sscanf(buffer, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }

        printf("Input tidak valid, masukkan angka antara %d dan %d.\n", min, max);
    }
}

void search_user_by_id_or_name(const char* role, const char* role_label,
                                void (*print_header)(), void (*print_result)(UserData)) {
    clear_input_buffer();
    int choice = get_int_input_in_range(
        "Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ", 1, 2);

    if (choice == 1) {
        int id = get_int_input_in_range("\n>>> Masukkan nomor ID: ", 1, 1000000);
        UserData result = binary_search_by_id(id);

        if (result.id == 0 || (role && strcmp(result.role, role) != 0)) {
            printf("\nTidak ditemukan %s dengan ID %d!\n", role_label, id);
        } else {
            printf("\nMenampilkan %s dengan nomor ID %d...\n", role_label, id);
            print_header();
            print_result(result);
        }

    } else {
        char name[MAX_STRING];
        get_string_input("\n>>> Masukkan nama: ", name, MAX_STRING);
        UserData result = sequential_search_by_name(name);

        if (result.id == 0 || (role && strcmp(result.role, role) != 0)) {
            printf("\nTidak ditemukan %s dengan nama %s!\n", role_label, name);
        } else {
            printf("\nMenampilkan %s dengan nama %s...\n", role_label, name);
            print_header();
            print_result(result);
        }
    }
}

// Binary search for ID (userList.buffer is not sorted)
UserData binary_search_by_id(int id) {
    // Create a copy of the user list to sort
    UserData* sortedUsers = malloc(userList.nEff * sizeof(UserData));
    if (sortedUsers == NULL) {
        printf("Error: Memory allocation failed\n");
        return;
    }
    
    memcpy(sortedUsers, userList.buffer, userList.nEff * sizeof(UserData));
    sequential_sort(sortedUsers, userList.nEff, compare_by_id_asc);
    // the sortedUsers is sorted.

    // proceed to the binary search action with sorted sortedUsers.
    int left = 0;
    int right = userList.nEff - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (sortedUsers[mid].id == id) {
            return sortedUsers[mid];
        }

        if (sortedUsers[mid].id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return create_user(0, "", "", "unknown");
}

// Sequential search for name
UserData sequential_search_by_name(const char* name) {
    for (int i = 0; i < userList.nEff; i++) {
        if (strcasecmp(userList.buffer[i].username, name) == 0) {
            return userList.buffer[i];
        }
    }
    return create_user(0, "", "", "unknown");
}

// Search patient by disease (returns array of patients and count)
void search_patient_by_disease(const char* disease, UserData** result, int* count) {
    *count = 0;

    for (int i = 0; i < userList.nEff; i++) {
        if (strcmp(userList.buffer[i].role, "pasien") == 0 && 
            strcasecmp(userList.buffer[i].riwayatPenyakit, disease) == 0) {
            (*count)++;
        }
    }

    if (*count == 0) {
        *result = NULL;
        return;
    }

    *result = (UserData*)malloc(*count * sizeof(UserData));
    if (*result == NULL) {
        *count = 0;
        return;
    }

    int index = 0;
    for (int i = 0; i < userList.nEff; i++) {
        if (strcmp(userList.buffer[i].role, "pasien") == 0 && 
            strcasecmp(userList.buffer[i].riwayatPenyakit, disease) == 0) {
            (*result)[index++] = userList.buffer[i];
        }
    }
}

// Compare functions for sorting
int compare_by_id_asc(const void* a, const void* b) {
    UserData* userA = (UserData*)a;
    UserData* userB = (UserData*)b;
    return userA->id - userB->id;
}

int compare_by_id_desc(const void* a, const void* b) {
    UserData* userA = (UserData*)a;
    UserData* userB = (UserData*)b;
    return userB->id - userA->id;
}

int compare_by_name_asc(const void* a, const void* b) {
    UserData* userA = (UserData*)a;
    UserData* userB = (UserData*)b;
    return strcasecmp(userA->username, userB->username);
}


// Fungsi pembantu untuk mengekstrak angka dari username
int extract_number_from_username(const char* username) {
    int number = 0;
    if (sscanf(username, "user%d", &number) == 1) {
        return number;
    }
    return -1; // Return -1 jika tidak menemukan angka
}

int compare_by_name_desc(const void* a, const void* b) {
    return -compare_by_name_asc(a, b);
}

void print_user_table_header() {
    printf("ID  |       Nama       |  Role   |      Penyakit    \n");
    printf("----|------------------|---------|------------------\n");
}

void print_patient_table_header() {
    printf("ID  |       Nama       |      Penyakit    \n");
    printf("----|------------------|------------------\n");
}

void print_doctor_table_header() {
    // printf("ID  |       Nama       |    Spesialisasi  \n");
    // printf("----|------------------|------------------\n");
    printf("ID  |       Nama       \n");
    printf("----|------------------\n");
}


void print_user_result(UserData user) {
    printf("%-3d | %-16s | %-7s | %-16s\n", 
           user.id, user.username, user.role, 
           strcmp(user.role, "pasien") == 0 ? user.riwayatPenyakit : "-");
}

void print_patient_result(UserData patient) {
    printf("%-3d | %-16s | %-16s\n", 
           patient.id, patient.username, patient.riwayatPenyakit);
}

void search_user() {

    clear_input_buffer();
    print_magnifying_glass();

    int choice = get_int_input_in_range(
        "Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ",
        1, 2
    );

    if (choice == 1) {
        int id = get_int_input_in_range("\n>>> Masukkan nomor ID user: ", 1, 1000000);

        UserData result = binary_search_by_id(id);
        if (result.id == 0) {
            printf("\nTidak ditemukan pengguna dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan pengguna dengan nomor ID %d...\n", id);
            print_user_table_header();
            print_user_result(result);
        }

    } else {
        char name[MAX_STRING];
        get_string_input("\n>>> Masukkan nama user: ", name, MAX_STRING);

        UserData result = sequential_search_by_name(name);
        if (result.id == 0) {
            printf("\nTidak ditemukan pengguna dengan nama %s!\n", name);
        } else {
            printf("\nMenampilkan pengguna dengan nama %s...\n", name);
            print_user_table_header();
            print_user_result(result);
        }
    }
}

void search_patient() {
    print_magnifying_glass();
    clear_input_buffer();
    int choice = get_int_input(
        "Cari berdasarkan?\n1. ID\n2. Nama\n3. Penyakit\n>>> Pilihan: ",
        1, 3
    );

    if (choice == 1) {
        // Misal ID pasien antara 1 sampai 1 juta (bisa disesuaikan)
        int id = get_int_input("\n>>> Masukkan nomor ID pasien: ", 1, 1000000);
        UserData result = binary_search_by_id(id);

        if (result.id == 0 || strcmp(result.role, "pasien") != 0) {
            printf("\nTidak ditemukan pasien dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan pasien dengan nomor ID %d...\n", id);
            print_patient_table_header();
            print_patient_result(result);
        }
    }
    else if (choice == 2) {
        char name[MAX_STRING];
        get_string_input("\n>>> Masukkan nama pasien: ", name, MAX_STRING);

        UserData result = sequential_search_by_name(name);

        if (result.id == 0 || strcmp(result.role, "pasien") != 0) {
            printf("\nTidak ditemukan pasien dengan nama %s!\n", name);
        } else {
            printf("\nMenampilkan pasien dengan nama %s...\n", name);
            print_patient_table_header();
            print_patient_result(result);
        }
    }
    else {
        char disease[MAX_STRING];
        get_string_input("\n>>> Masukkan nama penyakit: ", disease, MAX_STRING);

        UserData* results = NULL;
        int count = 0;
        search_patient_by_disease(disease, &results, &count);

        if (count == 0) {
            printf("\nTidak ditemukan pasien dengan penyakit %s!\n", disease);
            return;
        }

        int sort_choice = get_int_input(
            "\nUrutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ",
            1, 2
        );

        int order_choice = get_int_input(
            "\nUrutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ",
            1, 2
        );

        if (sort_choice == 1) {
            for (int i = 0; i < count - 1; i++) {
                for (int j = 0; j < count - i - 1; j++) {
                    if ((order_choice == 1 && results[j].id > results[j + 1].id) ||
                        (order_choice == 2 && results[j].id < results[j + 1].id)) {
                        UserData temp = results[j];
                        results[j] = results[j + 1];
                        results[j + 1] = temp;
                    }
                }
            }
        } else {
            for (int i = 0; i < count - 1; i++) {
                for (int j = 0; j < count - i - 1; j++) {
                    int cmp = strcasecmp(results[j].username, results[j + 1].username);
                    if ((order_choice == 1 && cmp > 0) ||
                        (order_choice == 2 && cmp < 0)) {
                        UserData temp = results[j];
                        results[j] = results[j + 1];
                        results[j + 1] = temp;
                    }
                }
            }
        }
        const char* kriteria = (sort_choice == 1) ? "ID" : "nama";
        const char* urutan = (order_choice == 1) ? "terurut ASC (naik)" : "terurut DESC (turun)";
        printf("\nMenampilkan pasien dengan penyakit %s dengan %s %s...\n", disease, kriteria, urutan);
        
        print_patient_table_header();
        for (int i = 0; i < count; i++) {
            print_patient_result(results[i]);
        }
        free(results);
    }
}

void search_doctor() {
    clear_input_buffer();
    print_magnifying_glass();
    int choice = get_int_input(
        "Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ",
        1, 2
    );

    if (choice == 1) {
        int id = get_int_input("\n>>> Masukkan nomor ID dokter: ", 1, 10000);
        UserData result = binary_search_by_id(id);
        
        if (result.id == 0 || strcmp(result.role, "dokter") != 0) {
            printf("\nTidak ditemukan dokter dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan dokter dengan nomor ID %d...\n", id);
            print_doctor_table_header();
            // print_user_result(result);
            print_doctor_result(result);
        }
    } else {
        char name[MAX_STRING];
        get_string_input("\n>>> Masukkan nama dokter: ", name, MAX_STRING);
        UserData result = sequential_search_by_name(name);
        
        if (result.id == 0 || strcmp(result.role, "dokter") != 0) {
            printf("\nTidak ditemukan dokter dengan nama %s!\n", name);
        } else {
            printf("\nMenampilkan dokter dengan nama %s...\n", name);
            print_doctor_table_header();
            // print_user_result(result);
            print_doctor_result(result);
        }
    }
}