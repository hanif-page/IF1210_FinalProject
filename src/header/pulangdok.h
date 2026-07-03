#ifndef PULANGDOK_H
#define PULANGDOK_H

#include <global-var.h>

void next_patient(Queue *patientIDs, Queue *patientQueueIDs);
void check_medicine_consumption_validity(DiseaseMedicineMap *dmm, Stack *s, int diseaseID, UserData *pUser, ConsumedMedicine *cm);
void pulangdok();

#endif