#ifndef GLOBAL_VAR_H
#define GLOBAL_VAR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <UserData.h>
#include <Set.h>
#include <HospitalConfig.h>
#include <boolean.h>
#include <UserDataList.h>
#include <Disease.h>
#include <Medicine.h>

#include <MapID.h>

// is there any recommendation max size from the tim Tubes?
#define MAX_LINE_LENGTH 2048
#define MAX_FIELDS 30  // Adjust based on the number of columns in CSV
#define MAX_STRING 250
#define MAX_ROOM 26 // max at Z alphabet
#define MAX_DISEASE 300
#define SHIFT_NUMBER 5

#define MAX_USER_DATA 9999
#define IDX_MIN 0
#define IDX_UNDEF -1

extern boolean isExit; // for a state to check if the while true in the src/main.c wants to be terminated or not.

// declaring variables for the parsed CSV file.
extern DiseaseList diseaseList;
extern Medicines medicineList;
extern UserDataList userList;
extern UserData currentUser;
extern Set doctorSet;  // Declaration of global variable (not a pointer)
extern Set patientSet;
extern Set managerSet;
extern Hospital hospital;
extern DiseaseMedicineMap diseaseToMedicineMap;

void sequential_sort(UserData *array, int count, int (*cmp)(const void *, const void *));

#endif