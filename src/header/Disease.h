#ifndef DISEASE_H
#define DISEASE_H

#include <global-var.h>

typedef struct {
    int id;
    char nama_penyakit[MAX_STRING];
    
    // Vital sign ranges
    float suhu_tubuh_min;
    float suhu_tubuh_max;
    
    int tekanan_darah_sistolik_min;
    int tekanan_darah_sistolik_max;
    
    int tekanan_darah_diastolik_min;
    int tekanan_darah_diastolik_max;
    
    int detak_jantung_min;
    int detak_jantung_max;
    
    float saturasi_oksigen_min;
    float saturasi_oksigen_max;
    
    int kadar_gula_darah_min;
    int kadar_gula_darah_max;
    
    float berat_badan_min;
    float berat_badan_max;
    
    int tinggi_badan_min;
    int tinggi_badan_max;
    
    int kadar_kolesterol_min;
    int kadar_kolesterol_max;
    
    int trombosit_min;
    int trombosit_max;
} Disease;

typedef struct {
    Disease *buffer;
    int nEff;
    int capacity;
} DiseaseList;

// Function prototypes
Disease create_disease(
    int id, const char* nama_penyakit,
    float suhu_min, float suhu_max,
    int sistolik_min, int sistolik_max,
    int diastolik_min, int diastolik_max,
    int jantung_min, int jantung_max,
    float oksigen_min, float oksigen_max,
    int gula_min, int gula_max,
    float berat_min, float berat_max,
    int tinggi_min, int tinggi_max,
    int kolesterol_min, int kolesterol_max,
    int trombosit_min, int trombosit_max
);

void print_disease(const Disease* disease);
boolean is_vital_signs_in_range(const Disease* disease, 
                           float suhu_tubuh,
                           int tekanan_darah_sistolik,
                           int tekanan_darah_diastolik,
                           int detak_jantung,
                           float saturasi_oksigen,
                           int kadar_gula_darah,
                           float berat_badan,
                           int tinggi_badan,
                           int kadar_kolesterol,
                           int trombosit);

void init_disease_list(DiseaseList *d);

void print_disease_list(const DiseaseList* diseaseList);

int get_diseaseID_by_diseaseName(char diseaseName[MAX_STRING]);

#endif