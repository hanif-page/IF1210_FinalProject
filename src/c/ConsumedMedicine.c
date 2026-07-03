#include <ConsumedMedicine.h>
#include <global-var.h>

ConsumedMedicine* get_consumed_medicine_by_patientID(int patientID){
    for(int i = 0; i < hospital.patientWithConsumedMedicineCount; i++){
        if(hospital.patientWithConsumedMedicine[i].patientID == patientID){
            return &hospital.patientWithConsumedMedicine[i];
        }
    }
    return NULL;
}

void delete_user_consume_medicine_by_patientID(ConsumedMedicine *m, int patientID, boolean isPatientResolved){
    if(IsEmpty(m->medicineIDs) == true || isPatientResolved == true){
        // do the deletion process

        int idx = -1;
        for(int i = 0; i < hospital.patientWithConsumedMedicineCount; i++){
            if(patientID == hospital.patientWithConsumedMedicine[i].patientID){
                idx = i;
                break;
            }
        }

        if(idx == -1){
            // not found
            return;
        }
        else{
            for(int i = idx; i < hospital.patientWithConsumedMedicineCount-1; i++){
                hospital.patientWithConsumedMedicine[i] = hospital.patientWithConsumedMedicine[i+1];
            }
        }
        // reducing the amount of patient with consume medicine
        hospital.patientWithConsumedMedicineCount--; 
    }
}