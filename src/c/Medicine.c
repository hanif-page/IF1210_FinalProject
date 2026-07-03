#include <Medicine.h>
#include <global-var.h>

void init_medicine_list(Medicines *m) {
    m->buffer = (Medicine*)malloc(MAX_USER_DATA * sizeof(Medicine));
    m->medicineCount = 0;
    m->capacity = MAX_USER_DATA;
}

void print_medicine_list(const Medicines* medicineList){
    if(medicineList->medicineCount > 0){
        for(int i = 0; i < medicineList->medicineCount; i++){
            printf("ID: %d, Nama Obat: %s\n", medicineList->buffer[i].medicineID, medicineList->buffer[i].medicineName);
        }
    }
    else printf("There's no medicine!\n");
}

Medicine* get_medicine_by_medicineID(int medicineID){
    for(int i = 0; i < medicineList.medicineCount; i++){
        if(medicineID == medicineList.buffer[i].medicineID){
            return &medicineList.buffer[i];
        }
    }

    return NULL;
}

void add_medicine(int id, const char* nama) {
    Medicine m;
    m.medicineID = id;
    strcpy(m.medicineName, nama);
    medicineList.buffer[medicineList.medicineCount++] = m;
}