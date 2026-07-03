#ifndef CONSUMED_MEDICINE_H
#define CONSUMED_MEDICINE_H

#include <Stack.h>

typedef struct ConsumedMedicine {
    Stack medicineIDs; // temporary variables
    int medicineCount;
    int patientID;
} ConsumedMedicine;

ConsumedMedicine* get_consumed_medicine_by_patientID(int patientID);

void delete_user_consume_medicine_by_patientID(ConsumedMedicine *m, int patientID, boolean isPatientResolved);

#endif
