#ifndef MEDICINE_INVENTORY_H
#define MEDICINE_INVENTORY_H

// #include <global-var.h>

typedef struct {
    int *medicineIDs;
    // int medicineIDs[MAX_MEDICINE];
    int medicineCount;
    int patientID;
} MedicineInventory;

MedicineInventory* get_medicine_inventory_by_patientID(int patientID);

void delete_user_medicine_by_index(MedicineInventory *m, int *val, int idx);

void delete_user_medicine_inventory_by_patientID(MedicineInventory *m,  int patientID);

#endif
