#ifndef MEDICINE_H
#define MEDICINE_H

#define MAX_STRING 250

typedef struct {
    int medicineID;
    char medicineName[MAX_STRING];
} Medicine;

typedef struct {
    int medicineCount;
    Medicine *buffer;
    int capacity;
} Medicines;

void init_medicine_list(Medicines *m);

void print_medicine_list(const Medicines* medicineList);

Medicine* get_medicine_by_medicineID(int medicineID);

#endif
