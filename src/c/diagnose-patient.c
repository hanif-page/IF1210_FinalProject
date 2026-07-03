#include <global-var.h>
#include <Queue.h>
#include <HospitalConfig.h>
#include <LinkedListV1.h>
#include <Room.h>
#include <diagnose-patient.h>

void diagnose_patient() {

    print_thinking_logo();
    
    if (diseaseList.nEff == 0) {
        printf("Error: Data penyakit belum dimuat!\n");
        return;
    } 

    // Check if doctor is assigned to a room
    Room* room = get_hospital_room_by_doctorID(&hospital, currentUser.id);
    
    if (room == NULL) {
        printf("\nAnda belum ditugaskan di ruangan manapun!\n");
        return;
    }

    // Check if there are patients to examine
    if (is_queue_empty(&room->patientIDs)) { 
        printf("\nTidak ada pasien untuk diperiksa!\n");
        return;
    }

    // Get current patient
    int patientID = room->patientIDs.head->data;
    UserData *patient = get_pUser_by_id(patientID);
    
    // Validate patient pointer
    if (patient == NULL) {
        printf("\nError: Data pasien tidak valid!\n");
        return;
    }

    // Check if patient is already diagnosed
    if (patient->isDiagnosed) {
        handle_already_diagnosed_patient(patient);
        return;
    }

    // Perform diagnosis
    perform_diagnosis(patient);

    // Mark patient as diagnosed
    patient->isDiagnosed = true;
    printf("\n");
}

// Helper function to handle already diagnosed patients
void handle_already_diagnosed_patient(UserData *patient) {
    if (patient->isGotMedicine) {
        printf("\nAnda harus memulangkan pasien dengan nama %s (ID: %d) terlebih dahulu!\n",
               patient->username, patient->id);
    } else {
        printf("\nAnda harus mengobati pasien dengan nama %s (ID: %d) terlebih dahulu!\n",
               patient->username, patient->id);
    }
}

// Helper function to perform actual diagnosis
void perform_diagnosis(UserData *patient) {
    boolean isDiagnosed = false;

    // printf("Number of diseases loaded: %d\n", diseaseList.nEff);
    // for (int i = 0; i < diseaseList.nEff; i++) {
    //     printf("Disease %d: %s\n", i, diseaseList.buffer[i].nama_penyakit);
    // }
    
    // Debug print patient vitals (optional)
    // print_patient_vitals(patient);

    for (int d = 0; d < diseaseList.nEff; d++) {
        Disease *disease = &diseaseList.buffer[d];
        
        if (is_vital_signs_in_range(disease, 
            patient->suhuTubuh, 
            patient->tekananDarahSistolik, 
            patient->tekananDarahDiastolik,
            patient->detakJantung,
            patient->saturasiOksigen,
            patient->kadarGulaDarah,
            patient->beratBadan,
            patient->tinggiBadan,
            patient->kadarKolestrol,
            patient->trombosit))
        {
            diagnose_disease(patient, disease);
            isDiagnosed = true;
            break;
        }   
    }

    if (!isDiagnosed) {
        printf("\n%s tidak terdiagnosis penyakit apapun!", patient->username);
        patient->isGotMedicine = true; // later, can directly PULANG in the validation of PULANGDOK (isDiagnosed true, isGotMedicine true, riwayatPenyakit = "")
        
    }
}

// Helper function to print patient vitals (for debugging)
void print_patient_vitals(UserData *patient) {
    printf("\nPatient vitals:\n");
    printf("Suhu: %.1f°C, TD: %d/%d mmHg, Detak Jantung: %d bpm\n",
           patient->suhuTubuh,
           patient->tekananDarahSistolik,
           patient->tekananDarahDiastolik,
           patient->detakJantung);
    printf("Oksigen: %.1f%%, Gula Darah: %.1d mg/dL\n",
           patient->saturasiOksigen,
           patient->kadarGulaDarah);
    printf("Berat Badan: %.1f kg, Tinggi Badan: %d cm\n",
           patient->beratBadan,
           patient->tinggiBadan);
    printf("Kolesterol: %.1d mg/dL, Trombosit: %d\n",
           patient->kadarKolestrol,
           patient->trombosit);
}

// Helper function to handle disease diagnosis
void diagnose_disease(UserData *patient, Disease *disease) {
    printf("\n%s terdiagnosa penyakit %s!", patient->username, disease->nama_penyakit);
    strncpy(patient->riwayatPenyakit, disease->nama_penyakit, MAX_STRING-1);
    patient->riwayatPenyakit[MAX_STRING-1] = '\0'; // Ensure null-termination
    
    // Future medicine initialization could go here
    // initialize_patient_medicine_needs(patient, disease->nama_penyakit);
}