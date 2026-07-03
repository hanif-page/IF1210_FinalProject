#include <string.h>
#include <MapID.h>

void init_map_id(DiseaseMedicineMap *m) {
    m->entryCount = 0;
    // set each medicineCount to 0
    for(int diseaseID = 1; diseaseID <= MAX_DISEASE; diseaseID++){
        int entryIdx = diseaseID-1;
        DiseaseMedicineMapEntry *entry = &m->entries[entryIdx];

        entry->medicineCount = 0;
    }
}

void insert_medicine_id(DiseaseMedicineMap *m, const int medicineID, const int diseaseID, const int drinkingOrder)
{
    int entryIdx = diseaseID-1;
    int medicineIdx = drinkingOrder-1;
    m->entries[entryIdx].medicineCount++;
    m->entries[entryIdx].orderedByDrinkingOrderMedicineIDs[medicineIdx] = medicineID;

    m->entryCount++;
}

void print_disease_medicine_map(DiseaseMedicineMap *m) {
    for (int diseaseID = 1; diseaseID <= MAX_DISEASE; diseaseID++) {
        int entryIdx = diseaseID - 1;
        DiseaseMedicineMapEntry *entry = &m->entries[entryIdx];
        
        // Skip empty entries if needed
        if (entry->medicineCount == 0) {
            // printf("0 ");
            continue;
        }
        
        printf("Disease ID: %d\n", diseaseID);
        for (int order = 0; order < entry->medicineCount; order++) {
            printf("  Order %d: Medicine ID %d\n", 
                   order + 1, 
                   entry->orderedByDrinkingOrderMedicineIDs[order]);
        }
    }
}

DiseaseMedicineMapEntry* get_disease_medicine_map_entry_by_diseaseID(int diseaseID, DiseaseMedicineMap *dmm){

    int entryIdx = diseaseID - 1;

    if(dmm->entries[entryIdx].medicineCount == 0) return NULL;
    else return &dmm->entries[entryIdx];
}