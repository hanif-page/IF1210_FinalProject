#include <get-input.h>
#include <menu-help.h>
#include <denah-hospital.h>
#include <exit.h>
#include <global-var.h>
#include <UserData.h>
#include <reset-password-user.h>
#include <register-user.h>
#include <register-doctor.h>
#include <Set.h>
#include <save-data.h>
#include <diagnose-patient.h>
#include <daftar-chekup.h>
#include <antrian-saya.h>
#include <drink-cure.h>
#include <drink-medicine.h>
#include <ngobatin.h>
#include <pulangdok.h>

void get_input(){
    char inp[MAX_STRING];
    
    printf("\n>>> ");
    scanf("%s", inp);
    
    if(strcmp(inp, "HELP") == 0) menu_help();
    else if(strcmp(inp, "LOGIN") == 0 && strcmp(currentUser.role, "unknown") == 0) login_user();
    else if(strcmp(inp, "REGISTER") == 0 && strcmp(currentUser.role, "unknown") == 0) register_user();
    else if(strcmp(inp, "LUPA_PASSWORD") == 0 && strcmp(currentUser.role, "unknown") != 0) reset_password(); 
    else if(strcmp(inp, "LOGOUT") == 0 && strcmp(currentUser.role, "unknown") != 0) logout_user();
    else if(strcmp(inp, "LIHAT_DENAH") == 0 && strcmp(currentUser.role, "unknown") != 0) print_denah();
    else if(strcmp(inp, "LIHAT_RUANGAN") == 0 && strcmp(currentUser.role, "unknown") != 0) print_ruangan();
    else if(strcmp(inp, "EXIT") == 0 && strcmp(currentUser.role, "unknown") != 0) exit_program();
    else if(strcmp(inp, "TAMBAH_DOKTER") == 0 && strcmp(currentUser.role, "manager") == 0) register_doctor();
    else if(strcmp(inp, "ASSIGN_DOKTER") == 0 && strcmp(currentUser.role, "manager") == 0) assign_doctor();
    else if(strcmp(inp, "CARI_USER") == 0 && strcmp(currentUser.role, "manager") == 0) search_user();
    else if(strcmp(inp, "CARI_PASIEN") == 0 && strcmp(currentUser.role, "manager") == 0) search_patient();
    else if(strcmp(inp, "CARI_DOKTER") == 0 && strcmp(currentUser.role, "manager") == 0) search_doctor();
    else if(strcmp(inp, "LIHAT_USER") == 0 && strcmp(currentUser.role, "manager") == 0) view_all_users();
    else if(strcmp(inp, "LIHAT_PASIEN") == 0 && strcmp(currentUser.role, "manager") == 0) view_patients();
    else if(strcmp(inp, "LIHAT_DOKTER") == 0 && strcmp(currentUser.role, "manager") == 0) view_doctors();
    else if(strcmp(inp, "SAVE") == 0 && strcmp(currentUser.role, "unknown") != 0) save_data();
    else if(strcmp(inp, "LIHAT_SEMUA_ANTRIAN") == 0 && strcmp(currentUser.role, "manager") == 0) display_hospital_queue();
    else if(strcmp(inp, "DIAGNOSIS") == 0 && strcmp(currentUser.role, "dokter") == 0) diagnose_patient();
    else if(strcmp(inp, "DAFTAR_CHECKUP") == 0 && strcmp(currentUser.role, "pasien") == 0) daftar_checkup();
    else if(strcmp(inp, "ANTRIAN") == 0 && strcmp(currentUser.role, "pasien") == 0) display_specific_patient_queue();
    else if(strcmp(inp, "MINUM_OBAT") == 0 && strcmp(currentUser.role, "pasien") == 0) drink_medicine();
    else if(strcmp(inp, "MINUM_PENAWAR") == 0 && strcmp(currentUser.role, "pasien") == 0) drink_cure();
    else if(strcmp(inp, "NGOBATIN") == 0 && strcmp(currentUser.role, "dokter") == 0) ngobatin();
    else if(strcmp(inp, "PULANGDOK") == 0 && strcmp(currentUser.role, "pasien") == 0) pulangdok();
    else {
        printf("\nMohon masukkan fungsi yang tepat sesuai role anda.\n");
        printf("Role Saat Ini: %s\n", strcmp(currentUser.role, "unknown") == 0 ? "(Belum Login)" : currentUser.role);
    }
}