// #include <MedicineInventory.h>
#include <global-var.h>

MedicineInventory* get_medicine_inventory_by_patientID(int patientID){
    for(int i = 0; i < hospital.inventoryCount; i++){
        if(hospital.inventories[i].patientID == patientID){
            return &hospital.inventories[i];
        }
    }
    return NULL;
}

void delete_user_medicine_by_index(MedicineInventory *m, int *val, int idx){
    if(m->medicineCount == 0 || idx > m->medicineCount) return;

    *val = m->medicineIDs[idx];

    // deletion
    for(int i = idx; i < m->medicineCount-1; i++){
        m->medicineIDs[i] = m->medicineIDs[i+1];
    }

    m->medicineCount--;
}

void delete_user_medicine_inventory_by_patientID(MedicineInventory *m,  int patientID){
    if(m->medicineCount == 0){
        // do the deletion process
        
        int idx = -1;
        // finding the index of the MedicineInventory first
        for(int i = 0; i < hospital.inventoryCount; i++){
            if(patientID == hospital.inventories[i].patientID){
                idx = i;
                break;
            }
        }

        if(idx == -1){
            // not found
            return;
        }
        else{
            for(int i = idx; i < hospital.inventoryCount-1; i++){
                hospital.inventories[i] = hospital.inventories[i+1];
            }
        }
        // reducing the amount of inventory
        hospital.inventoryCount--;
    }
}