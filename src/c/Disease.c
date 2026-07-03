#include <global-var.h>
#include <Disease.h>
#include <stdio.h>
#include <string.h>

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
    int trombosit_min, int trombosit_max)
{
    Disease d;
    d.id = id;
    strncpy(d.nama_penyakit, nama_penyakit, MAX_STRING - 1);
    d.nama_penyakit[MAX_STRING - 1] = '\0';
    
    d.suhu_tubuh_min = suhu_min;
    d.suhu_tubuh_max = suhu_max;
    
    d.tekanan_darah_sistolik_min = sistolik_min;
    d.tekanan_darah_sistolik_max = sistolik_max;
    
    d.tekanan_darah_diastolik_min = diastolik_min;
    d.tekanan_darah_diastolik_max = diastolik_max;
    
    d.detak_jantung_min = jantung_min;
    d.detak_jantung_max = jantung_max;
    
    d.saturasi_oksigen_min = oksigen_min;
    d.saturasi_oksigen_max = oksigen_max;
    
    d.kadar_gula_darah_min = gula_min;
    d.kadar_gula_darah_max = gula_max;
    
    d.berat_badan_min = berat_min;
    d.berat_badan_max = berat_max;
    
    d.tinggi_badan_min = tinggi_min;
    d.tinggi_badan_max = tinggi_max;
    
    d.kadar_kolesterol_min = kolesterol_min;
    d.kadar_kolesterol_max = kolesterol_max;
    
    d.trombosit_min = trombosit_min;
    d.trombosit_max = trombosit_max;
    
    return d;
}

void print_disease(const Disease* disease) {
    printf("Disease ID: %d\n", disease->id);
    printf("Nama Penyakit: %s\n", disease->nama_penyakit);
    printf("Suhu Tubuh Range: %.1f-%.1f °C\n", disease->suhu_tubuh_min, disease->suhu_tubuh_max);
    printf("Tekanan Darah Range: %d/%d - %d/%d mmHg\n", 
           disease->tekanan_darah_sistolik_min, disease->tekanan_darah_diastolik_min,
           disease->tekanan_darah_sistolik_max, disease->tekanan_darah_diastolik_max);
    printf("Detak Jantung Range: %d-%d bpm\n", disease->detak_jantung_min, disease->detak_jantung_max);
    printf("Saturasi Oksigen Range: %.1f-%.1f%%\n", disease->saturasi_oksigen_min, disease->saturasi_oksigen_max);
    printf("Kadar Gula Darah Range: %d-%d mg/dL\n", disease->kadar_gula_darah_min, disease->kadar_gula_darah_max);
    printf("Berat Badan Range: %.1f-%.1f kg\n", disease->berat_badan_min, disease->berat_badan_max);
    printf("Tinggi Badan Range: %d-%d cm\n", disease->tinggi_badan_min, disease->tinggi_badan_max);
    printf("Kadar Kolesterol Range: %d-%d mg/dL\n", disease->kadar_kolesterol_min, disease->kadar_kolesterol_max);
    printf("Trombosit Range: %d-%d x10^3/μL\n", disease->trombosit_min, disease->trombosit_max);
}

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
                           int trombosit) 
{
    return (suhu_tubuh >= disease->suhu_tubuh_min && suhu_tubuh <= disease->suhu_tubuh_max) &&
           (tekanan_darah_sistolik >= disease->tekanan_darah_sistolik_min && 
            tekanan_darah_sistolik <= disease->tekanan_darah_sistolik_max) &&
           (tekanan_darah_diastolik >= disease->tekanan_darah_diastolik_min && 
            tekanan_darah_diastolik <= disease->tekanan_darah_diastolik_max) &&
           (detak_jantung >= disease->detak_jantung_min && 
            detak_jantung <= disease->detak_jantung_max) &&
           (saturasi_oksigen >= disease->saturasi_oksigen_min && 
            saturasi_oksigen <= disease->saturasi_oksigen_max) &&
           (kadar_gula_darah >= disease->kadar_gula_darah_min && 
            kadar_gula_darah <= disease->kadar_gula_darah_max) &&
           (berat_badan >= disease->berat_badan_min && 
            berat_badan <= disease->berat_badan_max) &&
           (tinggi_badan >= disease->tinggi_badan_min && 
            tinggi_badan <= disease->tinggi_badan_max) &&
           (kadar_kolesterol >= disease->kadar_kolesterol_min && 
            kadar_kolesterol <= disease->kadar_kolesterol_max) &&
           (trombosit >= disease->trombosit_min && 
            trombosit <= disease->trombosit_max);
}

void init_disease_list(DiseaseList *d) {
    d->buffer = (Disease*)malloc(MAX_USER_DATA * sizeof(Disease));
    d->nEff = 0;
    d->capacity = MAX_USER_DATA;
}

void print_disease_list(const DiseaseList* diseaseList){
    if(diseaseList->nEff > 0){
        for(int i = 0; i < diseaseList->nEff; i++){
            print_disease(&diseaseList->buffer[i]);
            printf("\n");
        }
    }
    else printf("There's no disease!\n");
}

int get_diseaseID_by_diseaseName(char diseaseName[MAX_STRING])
{
    for(int i = 0; i < diseaseList.nEff; i++){
        if(strcmp(diseaseName, diseaseList.buffer[i].nama_penyakit) == 0){
            return diseaseList.buffer[i].id;
        }
    }

    return -1; // if not found
}