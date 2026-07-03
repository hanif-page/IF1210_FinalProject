#ifndef HOSPITAL_CONFIG_H
#define HOSPITAL_CONFIG_H

#include <Room.h>
#include <MedicineInventory.h>
#include <Matrix.h>
#include <consumedMedicine.h>

#define MAX_PATIENTS_PER_ROOM 25
#define MAX_MEDICINES_PER_PATIENT 25

typedef struct {
    Matrix *rooms; // 2D matrix of rooms
    int rows, cols; // Hospital dimensions
    int maxPatients; // Max patients per room
    int maxQueue; // Max queue outside per room
    MedicineInventory *inventories; // Patient inventories
    int inventoryCount; // Number of patients with inventories
    int patientWithConsumedMedicineCount; // Number of patients with consumed medicine
    ConsumedMedicine *patientWithConsumedMedicine;

} Hospital;

// Function prototypes
void init_hospital(Hospital *hospital);
Hospital* create_hospital(int rows, int cols, int maxPatients);
void destroy_hospital(Hospital *hospital);
Room* get_hospital_room(Hospital *hospital, int row, int col);
Room* get_hospital_room_by_doctorID(Hospital *hospital, int doctorID);
Room *get_hospital_room_by_code(Hospital *hospital, char roomCode[2]);
Room *get_hospital_room_by_patientID(Hospital *hospital, int patientID, char *roomCode, boolean *isOutside);
int set_hospital_room(Hospital *hospital, int row, int col, Room room);
void print_hospital(Hospital *hospital);

#endif
