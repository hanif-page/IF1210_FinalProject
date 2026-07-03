#include <drink-medicine.h>
#include <global-var.h>

#include <MedicineInventory.h>

void drink_medicine()
{
    print_drink_logo();
    MedicineInventory* meds = get_medicine_inventory_by_patientID(currentUser.id);
    
    if(meds == NULL){
        printf("\nTidak ada obat pada inventory!\n");
    }
    else{
        if(meds->medicineCount > 0){
            printf("\n============ DAFTAR OBAT ============\n\n");
            for(int i = 0; i < meds->medicineCount; i++){
                printf("%d. %s\n", i+1, get_medicine_by_medicineID(meds->medicineIDs[i])->medicineName);
            }
            printf("\n");
        
            int inpNumber;
        
            printf(">>> Pilih obat untuk diminum: ");
            scanf("%d", &inpNumber);
        
            while(inpNumber < 1 || inpNumber > meds->medicineCount){
                printf("\nPilihan nomor tidak tersedia!\n");
    
                printf("\n>>> Pilih obat untuk diminum: ");
                scanf("%d", &inpNumber);
            }
            int medicineID;
    
            // deleting the element with value meds->medicineIDs[i] from the inventory
            delete_user_medicine_by_index(meds, &medicineID, inpNumber-1);
            // hospital.inventoryCount--;
            delete_user_medicine_inventory_by_patientID(meds, currentUser.id);
    
            printf("\nGLEKGLEKGLEK... %s berhasil diminum!!!\n", get_medicine_by_medicineID(medicineID)->medicineName);
    
            // check if a ConsumedMedicine with ID = currentUser.id exist
            if(get_consumed_medicine_by_patientID(currentUser.id) != NULL){
                // founded
                Push(&get_consumed_medicine_by_patientID(currentUser.id)->medicineIDs, medicineID);
            }
            else {
                // not found, add a new ConsumeMedicine item inside the array of patientWithConsumeMedicine
    
                hospital.patientWithConsumedMedicine[hospital.patientWithConsumedMedicineCount].patientID = currentUser.id;
                hospital.patientWithConsumedMedicine[hospital.patientWithConsumedMedicineCount].medicineCount = 1;
                CreateEmpty(&hospital.patientWithConsumedMedicine[hospital.patientWithConsumedMedicineCount].medicineIDs);
                Push(&hospital.patientWithConsumedMedicine[hospital.patientWithConsumedMedicineCount].medicineIDs, medicineID);
    
                // +1, because previously the consumed medicine is NULL
                hospital.patientWithConsumedMedicineCount++;
            }   
        }
        else{
            printf("\nTidak ada obat pada inventory!\n");
        }
    }

    
}