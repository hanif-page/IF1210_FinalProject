#include <global-var.h>
#include <Set.h>
#include <MedicineInventory.h>
#include <HospitalConfig.h>
#include <Matrix.h>
#include <Room.h>
#include <ConsumedMedicine.h>
#include <Medicine.h>
#include <password-cipher.h>

static int is_space(char c) {
    // Check for standard whitespace characters:
    // space, \t (tab), \n (newline), \v (vertical tab),
    // \f (form feed), \r (carriage return)
    return (c == ' ' || c == '\t' || c == '\n' || 
            c == '\v' || c == '\f' || c == '\r');
}

// Custom is_digit implementation
static int is_digit(char c) {
    // Check if character is between '0' and '9' in ASCII
    return (c >= '0' && c <= '9');
}

void parse_csv_line(char *line, char **fields, int *num_fields) {
    // fields:
    // ["1", "joko", "pass123", "pasien", ...]

    int inside_quotes = 0;
    char *current_field_start = line;
    *num_fields = 0;

    for (char *c = line; *c; c++) {
        if (*c == '"') {
            inside_quotes = !inside_quotes;
        } else if (*c == ';' && !inside_quotes) {
            *c = '\0';
            fields[(*num_fields)++] = current_field_start;
            current_field_start = c + 1;
        }
    }
    // Add the last field
    if (*current_field_start != '\0' || line[strlen(line) - 1] == ';') {
        fields[(*num_fields)++] = current_field_start;
    }
}

// a more stable version of csv line parser!
void parse_csv_line_fixed(char *line, char **fields, int *num_fields) {
    *num_fields = 0;
    char *current_field_start = line;
    
    // Handle empty line
    if (!line || *line == '\0') {
        return;
    }
    
    for (char *c = line; ; c++) {
        if (*c == ';' || *c == '\0') {
            // Found a delimiter or end of string
            char end_char = *c;
            *c = '\0'; // Temporarily null-terminate this field
            
            fields[(*num_fields)++] = current_field_start;
            
            if (end_char == '\0') {
                break; // End of string reached
            }
            
            current_field_start = c + 1;
        }
    }
}

void parse_user_data(char **fields, int num_fields, UserData *user) {
    if (num_fields < 4) return; // At least id, username, password, role must exist

    user->id = atoi(fields[0]);
    strncpy(user->username, fields[1], sizeof(user->username) - 1);
    
    // PASSWORD ASSUMPTION
    // assume the stored password in .csv file are already encrypted with the caesar cipher algorithm with 5 shift.
    strncpy(user->password, fields[2], sizeof(user->password) - 1);

    strncpy(user->role, fields[3], sizeof(user->role) - 1);

    if (num_fields > 4) {
        strncpy(user->riwayatPenyakit, fields[4], sizeof(user->riwayatPenyakit) - 1);
    } else {
        user->riwayatPenyakit[0] = '\0';
    }

    // Parse numeric fields (a validation process used to handle empty string)
    user->suhuTubuh = (num_fields > 5 && fields[5][0] != '\0') ? atof(fields[5]) : 0.0f;
    user->tekananDarahSistolik = (num_fields > 6 && fields[6][0] != '\0') ? atoi(fields[6]) : 0;
    user->tekananDarahDiastolik = (num_fields > 7 && fields[7][0] != '\0') ? atoi(fields[7]) : 0;
    user->detakJantung = (num_fields > 8 && fields[8][0] != '\0') ? atoi(fields[8]) : 0;
    user->saturasiOksigen = (num_fields > 9 && fields[9][0] != '\0') ? atof(fields[9]) : 0.0f;
    user->kadarGulaDarah = (num_fields > 10 && fields[10][0] != '\0') ? atoi(fields[10]) : 0;
    user->beratBadan = (num_fields > 11 && fields[11][0] != '\0') ? atof(fields[11]) : 0.0f;
    user->tinggiBadan = (num_fields > 12 && fields[12][0] != '\0') ? atoi(fields[12]) : 0;
    user->kadarKolestrol = (num_fields > 13 && fields[13][0] != '\0') ? atoi(fields[13]) : 0;
    // user->kadarKolestrolLDL = (num_fields > 14 && fields[14][0] != '\0') ? atoi(fields[14]) : 0;
    user->trombosit = (num_fields > 14 && fields[14][0] != '\0') ? atoi(fields[14]) : 0; // removed kadarKolestrolLDL column
}

// parsing the doctor username data to a set
void parse_doctor_username(char *username){
    // the doctorSet is a global variable
    item_set_add(&doctorSet, username);
}

void parse_patient_username(char *username){
    // the doctorSet is a global variable
    item_set_add(&patientSet, username);
}

void parse_manager_username(char *username){
    // the doctorSet is a global variable
    item_set_add(&managerSet, username);
}

static int read_line(FILE *file, char *buffer, int maxLen) {
    if (!fgets(buffer, maxLen, file)) return false;
    
    // Remove newline if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') {
        buffer[len-1] = '\0';
    }
    return true;
}

// Parse integers from a string
static int parse_ints(char *str, int *values, int maxCount) {
    const char *p = str;
    int count = 0;
    
    while (*p && count < maxCount) {
        // Skip whitespace
        while (*p && is_space(*p)) p++;
        if (!*p) break;
        
        // Parse number
        int num = 0;
        int sign = 1;
        
        if (*p == '-') {
            sign = -1;
            p++;
        }
        
        while (*p && is_digit(*p)) {
            num = num * 10 + (*p - '0');
            p++;
        }
        
        values[count++] = num * sign;
    }
    
    return count;
}

void load_hospital_config(const char folderName[MAX_STRING]) {
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/config.txt", folderName);

    FILE *configFile = fopen(path, "r");
    if (!configFile) {
        perror("Error opening config.txt");
        return;
    }

    char line[MAX_LINE_LENGTH];
    // the hospital variable are initialized in the global-var.c

    // Line 1: Dimensions (2 3)
    read_line(configFile, line, MAX_LINE_LENGTH);
    int dimensions[2];
    parse_ints(line, dimensions, 2);

    hospital.rows = dimensions[0];
    hospital.cols = dimensions[1];

    // Line 2: Max patients and Max queue (3 4)
    read_line(configFile, line, MAX_LINE_LENGTH);
    parse_ints(line, dimensions, 2);
    hospital.maxPatients = dimensions[0];
    hospital.maxQueue = dimensions[1];

    // Allocate room matrix
    hospital.rooms = create_matrix(hospital.rows, hospital.cols);

    // Parse rooms (lines 3-8)
    for (int i = 0; i < hospital.rows * hospital.cols; i++) {
        read_line(configFile, line, MAX_LINE_LENGTH);
        
        int values[MAX_PATIENTS_PER_ROOM + 1]; // +1 for doctor ID
        int count = parse_ints(line, values, (MAX_PATIENTS_PER_ROOM*2) + 1);

        int row = i / hospital.cols;
        int col = i % hospital.cols;

        // Get the room from the matrix (the hospital is already allocated)
        Room *room = create_room(values[0], hospital.maxPatients, hospital.maxQueue);

        // Initialize queues
        init_queue(&room->patientIDs);
        init_queue(&room->patientQueueIDs);

        // Process patient IDs and queue IDs
        for(int j = 1; j < count; j++) {
            if(j > hospital.maxPatients) {
                // Add to patient queue
                enqueue(&room->patientQueueIDs, values[j]);
            } else {
                // Add to room patients
                if(values[j] == 0) break;
                enqueue(&room->patientIDs, values[j]);
            }

            // editing the isInQueue value
            get_pUser_by_id(values[j])->isInQueue = true;

            // check if the disease is empty or not
            if(!(strcmp(get_pUser_by_id(values[j])->riwayatPenyakit, "") == 0)){
                // there's a riwayat penyakit in the patient data
                get_pUser_by_id(values[j])->isDiagnosed = true;
            }
        }

        set_matrix_item(hospital.rooms, row, col, room);
    }

    // Line 9: Inventory count (2)
    read_line(configFile, line, MAX_LINE_LENGTH);
    hospital.inventoryCount = atoi(line);
    hospital.inventories = malloc(MAX_USER_DATA * sizeof(MedicineInventory)); // setting up for the maximum amount of user
    if (hospital.inventoryCount > 0) {
        
        // Parse inventories (lines 10-11)
        for (int i = 0; i < hospital.inventoryCount; i++) {
            read_line(configFile, line, MAX_LINE_LENGTH);
            
            int values[MAX_MEDICINES_PER_PATIENT + 1]; // +1 for patient ID
            int count = parse_ints(line, values, MAX_MEDICINES_PER_PATIENT + 1);
            
            hospital.inventories[i].patientID = values[0];
            
            // setting the user with patientID isDiagnosed is True and isGetMedicine is True
            UserData *pUser = get_pUser_by_id(hospital.inventories[i].patientID);
            pUser->isDiagnosed = true;
            pUser->isGotMedicine = true;

            hospital.inventories[i].medicineCount = count - 1;
            hospital.inventories[i].medicineIDs = malloc(MAX_MEDICINES_PER_PATIENT * sizeof(int));
            
            memcpy(hospital.inventories[i].medicineIDs, values + 1, hospital.inventories[i].medicineCount * sizeof(int));
        }
    }

    // Line 12: Customer have consumed their Medicine count (1)
    read_line(configFile, line, MAX_LINE_LENGTH);
    hospital.patientWithConsumedMedicineCount = atoi(line);
    hospital.patientWithConsumedMedicine = malloc(MAX_USER_DATA * sizeof(ConsumedMedicine)); // setting up for the maximum amount of user
    if(hospital.patientWithConsumedMedicineCount > 0) {

        for(int i = 0; i < hospital.patientWithConsumedMedicineCount; i++) {
            read_line(configFile, line, MAX_LINE_LENGTH);

            int values[MAX_MEDICINES_PER_PATIENT + 1];
            int count = parse_ints(line, values, MAX_MEDICINES_PER_PATIENT + 1);

            hospital.patientWithConsumedMedicine[i].patientID = values[0];

            // setting the user with patientID isDiagnosed is True and isGetMedicine is True
            UserData *pUser = get_pUser_by_id(hospital.patientWithConsumedMedicine[i].patientID);
            pUser->isDiagnosed = true;
            pUser->isGotMedicine = true;

            hospital.patientWithConsumedMedicine[i].medicineCount = count - 1;
            // hospital.patientWithConsumedMedicine[i].medicineIDs = malloc(hospital.patientWithConsumedMedicine[i].medicineCount * sizeof(int));

            // refactor the code to follow the Stack ADT rules
            CreateEmpty(&hospital.patientWithConsumedMedicine[i].medicineIDs);

            for(int j = hospital.patientWithConsumedMedicine[i].medicineCount; j > 0; j--){
                Push(&hospital.patientWithConsumedMedicine[i].medicineIDs, values[j]);
            }

            // memcpy(hospital.patientWithConsumedMedicine[i].medicineIDs, values + 1, hospital.patientWithConsumedMedicine[i].medicineCount * sizeof(int));
            
        }
    }

    fclose(configFile);
}

void load_user_data(const char folderName[MAX_STRING])
{
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/user.csv", folderName);

    FILE *userFile = fopen(path, "r");
    if (!userFile) {
        perror("Error opening config.txt");
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), userFile); // Skip header line

    while (fgets(line, sizeof(line), userFile)) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline

        char *fields[MAX_FIELDS];
        int num_fields = 0;

        parse_csv_line(line, fields, &num_fields);

        UserData user;
        parse_user_data(fields, num_fields, &user);
        userList.buffer[userList.nEff++] = user;

        // appending doctor username to the global doctor set
        // or patient username to the global patient set
        if(strcmp(fields[3], "dokter") == 0) parse_doctor_username(fields[1]);
        else if(strcmp(fields[3], "pasien") == 0) parse_patient_username(fields[1]);
        else if(strcmp(fields[3], "manager") == 0) parse_manager_username(fields[1]);
    }

    fclose(userFile);
}

void load_disease_data(const char *folderName)
{
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/penyakit.csv", folderName);

    FILE *diseaseFile = fopen(path, "r");
    if (!diseaseFile) {
        perror("Failed to open penyakit.csv");
        return;
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), diseaseFile); // Skip header line

    while (fgets(line, sizeof(line), diseaseFile) && diseaseList.nEff < MAX_USER_DATA) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline

        char *fields[MAX_FIELDS];
        int num_fields = 0;
        parse_csv_line_fixed(line, fields, &num_fields);

        if (num_fields < 22) {
            printf("Warning: Incomplete disease data in line: %s\n", line);
            continue;
        }

        Disease d;
        d.id = atoi(fields[0]);
        strncpy(d.nama_penyakit, fields[1], MAX_STRING - 1);
        
        d.suhu_tubuh_min = atof(fields[2]);
        d.suhu_tubuh_max = atof(fields[3]);
        
        d.tekanan_darah_sistolik_min = atoi(fields[4]);
        d.tekanan_darah_sistolik_max = atoi(fields[5]);
        
        d.tekanan_darah_diastolik_min = atoi(fields[6]);
        d.tekanan_darah_diastolik_max = atoi(fields[7]);
        
        d.detak_jantung_min = atoi(fields[8]);
        d.detak_jantung_max = atoi(fields[9]);
        
        d.saturasi_oksigen_min = atof(fields[10]);
        d.saturasi_oksigen_max = atof(fields[11]);
        
        d.kadar_gula_darah_min = atoi(fields[12]);
        d.kadar_gula_darah_max = atoi(fields[13]);
        
        d.berat_badan_min = atof(fields[14]);
        d.berat_badan_max = atof(fields[15]);
        
        d.tinggi_badan_min = atoi(fields[16]);
        d.tinggi_badan_max = atoi(fields[17]);
        
        d.kadar_kolesterol_min = atoi(fields[18]);
        d.kadar_kolesterol_max = atoi(fields[19]);
        
        d.trombosit_min = atoi(fields[20]);
        d.trombosit_max = atoi(fields[21]);

        diseaseList.buffer[diseaseList.nEff++] = d;
    }

    fclose(diseaseFile);
}

void load_medicine_data(const char *folderName)
{
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/obat.csv", folderName);

    FILE *medicineFile = fopen(path, "r");
    if (!medicineFile) {
        perror("Failed to open obat.csv");
        return;
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), medicineFile); // Skip header line

    medicineList.medicineCount = 0;

    // print_disease_list(&diseaseList);

    while (fgets(line, sizeof(line), medicineFile) && medicineList.medicineCount < MAX_USER_DATA) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline

        char *fields[MAX_FIELDS];
        int num_fields = 0;
        parse_csv_line_fixed(line, fields, &num_fields);

        if (num_fields < 2) continue; // Skip incomplete entries

        Medicine m; 
        m.medicineID = atoi(fields[0]);
        strncpy(m.medicineName, fields[1], MAX_STRING - 1);

        // solving the carriage return problem
        if(m.medicineName[strlen(m.medicineName)-1] == '\r'){
            m.medicineName[strlen(m.medicineName)-1] = '\0';
        }

        medicineList.buffer[medicineList.medicineCount++] = m;
    }

    fclose(medicineFile);
}

void load_medicine_disease_map(const char *folderName)
{
    char path[MAX_STRING];
    snprintf(path, sizeof(path), "../data/%s/obat_penyakit.csv", folderName);

    FILE *medicineToDiseaseFile = fopen(path, "r");
    if (!medicineToDiseaseFile) {
        perror("Failed to open obat_penyakit.csv");
        return;
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), medicineToDiseaseFile); // Skip header line

    while (fgets(line, sizeof(line), medicineToDiseaseFile) && diseaseToMedicineMap.entryCount < MAX_DISEASE) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline

        char *fields[MAX_FIELDS];
        int num_fields = 0;
        parse_csv_line_fixed(line, fields, &num_fields);

        if (num_fields < 3) continue; // Skip incomplete entries

        // m.medicineID = atoi(fields[0]);
        // m.diseaseID = atoi(fields[1]);
        // m.consumingOrder = atoi(fields[2]);
        insert_medicine_id(&diseaseToMedicineMap, atoi(fields[0]), atoi(fields[1]), atoi(fields[2]));


        // medicineToDiseaseList.buffer[medicineToDiseaseList.mapCount++] = m;
    }

    fclose(medicineToDiseaseFile);
}

void load_data(char folderName[MAX_STRING]) {
    // initializing all the needed abstract data type variables.
    init_disease_list(&diseaseList);
    init_medicine_list(&medicineList);
    init_user_list(&userList);
    init_item_set(&doctorSet);
    init_item_set(&patientSet);
    init_item_set(&managerSet);
    init_hospital(&hospital);
    init_map_id(&diseaseToMedicineMap);

    // // load the data from the required files
    load_user_data(folderName);
    load_disease_data(folderName);
    load_medicine_data(folderName);
    load_hospital_config(folderName); 
    load_medicine_disease_map(folderName);
    
    // test initial user data
    // printf("\n");
    // print_item_set(&doctorSet);
    // print_item_set(&patientSet);
    // print_item_set(&managerSet);

    // print_hospital(&hospital);printf("\n");
    // print_disease_list(&diseaseList);
    // print_medicine_list(&medicineList);printf("\n");
    // print_disease_medicine_map(&diseaseToMedicineMap);

    // return false;
}