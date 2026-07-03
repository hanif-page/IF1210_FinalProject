
#ifndef MAP_ID_H
#define MAP_ID_H

#include <HospitalConfig.h> // possible error in using the MAX_MEDICINES_PER_PATIENT

#define MAX_STRING 250
#define MAX_DISEASE 300

typedef struct {
    // char nama_penyakit[MAX_STRING];
    int orderedByDrinkingOrderMedicineIDs[MAX_MEDICINES_PER_PATIENT]; // access this with the drinkingOrder => drinkingOrder = 1 => index = ID-1 = 1
    int medicineCount;
} DiseaseMedicineMapEntry;

typedef struct {
    DiseaseMedicineMapEntry entries[MAX_DISEASE]; // access this with the penyakit ID => ID = 2 (vitamin C) => index = ID-1 = 1
    int entryCount;
} DiseaseMedicineMap;

// void init_map_id(MapID *m);

void init_map_id(DiseaseMedicineMap *m);

void insert_medicine_id(DiseaseMedicineMap *m, const int medicineID, const int diseaseID, const int drinkingOrder);

void print_disease_medicine_map(DiseaseMedicineMap *m);

DiseaseMedicineMapEntry* get_disease_medicine_map_entry_by_diseaseID(int diseaseID, DiseaseMedicineMap *dmm);

#endif