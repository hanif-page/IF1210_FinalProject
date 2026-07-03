#include <drink-cure.h>
#include <global-var.h>

void drink_cure()
{
    print_undo_logo();
    ConsumedMedicine* cm = get_consumed_medicine_by_patientID(currentUser.id);
    MedicineInventory* mi = get_medicine_inventory_by_patientID(currentUser.id);

    if(cm == NULL){
        printf("\nPerut kosong!! Belum ada obat yang dimakan.\n");
    }
    else{
        // cm != NULL

        if(IsEmpty(cm->medicineIDs) == true){
            printf("\nPerut kosong!! Belum ada obat yang dimakan.\n");
        }
        else{
            int poppedMedicineID;
    
            Pop(&cm->medicineIDs, &poppedMedicineID);
            cm->medicineCount--;
            delete_user_consume_medicine_by_patientID(cm, currentUser.id, false);
            
            // check if mi is NULL or not
            if(mi != NULL){
                mi->medicineIDs[mi->medicineCount++] = poppedMedicineID;
            }
            else{
                // mi == NULL
                hospital.inventories[hospital.inventoryCount].patientID = currentUser.id;
                hospital.inventories[hospital.inventoryCount].medicineCount = 1;

                // hospital.inventories[hospital.inventoryCount].medicineIDs[0] = poppedMedicineID;
                hospital.inventories[hospital.inventoryCount].medicineIDs = malloc(MAX_MEDICINES_PER_PATIENT * sizeof(int));
                hospital.inventories[hospital.inventoryCount].medicineIDs[0] = poppedMedicineID;
                
                // +1, because previously this inventory is NULL
                hospital.inventoryCount++;

            }
    
            printf("\nUwekkk!!! %s keluar dan kembali ke inventory\n", get_medicine_by_medicineID(poppedMedicineID)->medicineName);
        }

    }

    // print_hospital(&hospital); // testing code
}