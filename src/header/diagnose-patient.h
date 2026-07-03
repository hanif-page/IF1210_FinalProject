#ifndef DIAGNOSE_PATIENT_H
#define DIAGNOSE_PATIENT_H

#include <Queue.h>
#include <Disease.h>

void diagnose_patient();
void handle_already_diagnosed_patient(UserData *patient);
void perform_diagnosis(UserData *patient);
void print_patient_vitals(UserData *patient);
void diagnose_disease(UserData *patient, Disease *disease);

#endif