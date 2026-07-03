#include <menu-help.h>
#include <get-input.h>
#include <global-var.h>
#include <UserData.h> // weirdly, this must be included. Otherwise, the currentUser.role does not work?

void menu_help()
{
    print_adit_tolongin_logo();
    printf("\n============= HELP =============\n");
    if(strcmp(currentUser.role, "unknown") == 0){
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("\n\t1. LOGIN: Masuk ke dalam akun yang sudah terdaftar");
        printf("\n\t2. REGISTER: Membuat akun baru");
        printf("\n\t3. HELP: Menampilkan list fungsi yang dapat diakses");
        printf("\n");
    }
    else if (strcmp(currentUser.role, "dokter") == 0){
        printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", currentUser.username);
        printf("\n\t1. LOGOUT: Keluar dari akun saat ini");
        printf("\n\t2. LUPA_PASSWORD: Update Password dari akun yang telah terdaftar");
        printf("\n\t3. HELP: Menampilkan list fungsi yang dapat diakses");
        printf("\n\t4. LIHAT_DENAH: Menampilkan denah rumah sakit saat ini");
        printf("\n\t4. LIHAT_RUANGAN <<Kode Ruangan>>: Menampilkan detail ruangan dari Kode Ruangan yang diinput");
        printf("\n\t5. DIAGNOSIS: Menampilkan penyakit dari pasien berdasarkan data pasien");
        printf("\n\t6. NGOBATIN: Menampilkan list dari obat yang perlu diberikan kepada pasien yang telah didiagnosis");
        printf("\n\t7. SAVE: Menyimpan data");
        printf("\n\t8. EXIT: Keluar dari program dan menyimpan data (jika diinginkan)");
        printf("\n");
    }
    else if (strcmp(currentUser.role, "pasien") == 0){
        printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", currentUser.username);
        printf("\n\t1. LOGOUT: Keluar dari akun saat ini");
        printf("\n\t2. LUPA_PASSWORD: Update Password dari akun yang telah terdaftar");
        printf("\n\t3. HELP: Menampilkan list fungsi yang dapat diakses");
        printf("\n\t4. LIHAT_DENAH: Menampilkan denah rumah sakit saat ini");
        printf("\n\t5. LIHAT_RUANGAN <<Kode Ruangan>>: Menampilkan detail ruangan dari Kode Ruangan yang diinput");
        printf("\n\t6. PULANGDOK: Menampilkan status apakah pasien dapat pulang atau tidak berdasarkan hasil diagnosis dan pengonsumsian obat");
        printf("\n\t7. DAFTAR_CHECKUP: Menjalankan proses pendaftaran check up untuk pasien");
        printf("\n\t8. ANTRIAN: Menampilkan status antrian dari pasien yang telah melakukan pendaftaran check up");
        printf("\n\t9. MINUM_OBAT: Menampilkan urutan obat yang harus dikonsumsi dan melakukan proses minum obat berdasarkan pemilihan pasien");
        printf("\n\t10. MINUM_PENAWAR: Mengeluarkan obat yang terakhir diminum oleh pasien dan mengembalikan obat ke inventory");
        printf("\n\t11. SAVE: Menyimpan data");
        printf("\n\t12. EXIT: Keluar dari program dan menyimpan data (jika diinginkan)");
        printf("\n");
    }   
    else if (strcmp(currentUser.role, "manager") == 0){
        printf("Halo Manager %s. Kenapa kamu memanggil command HELP? kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", currentUser.username);
        printf("\n\t1. LOGOUT: Keluar dari akun saat ini");
        printf("\n\t2. LUPA_PASSWORD: Update Password dari akun yang telah terdaftar");
        printf("\n\t3. HELP: Menampilkan list fungsi yang dapat diakses");
        printf("\n\t4. LIHAT_DENAH: Menampilkan denah rumah sakit saat ini");
        printf("\n\t4. LIHAT_RUANGAN <<Kode Ruangan>>: Menampilkan detail ruangan dari Kode Ruangan yang diinput");
        printf("\n\t5. LIHAT_USER: Menampilkan data semua user");
        printf("\n\t6. LIHAT_PASIEN: Menampilkan data semua user dengan role pasien");
        printf("\n\t7. LIHAT_DOKTER: Menampilkan data semua user dengan role dokter");
        printf("\n\t8. CARI_USER: Mencari data dari suatu user");
        printf("\n\t9. CARI_PASIEN: Mencari data dari suatu user dengan role pasien");
        printf("\n\t10. CARI_DOKTER: Mencari data dari suatu user dengan role dokter");
        printf("\n\t11. LIHAT_SEMUA_ANTRIAN: Menampilkan denah rumah sakit saat ini dan menampilkan detail ruangan dari seluruh Kode Ruangan");
        printf("\n\t12. TAMBAH_DOKTER: Menambahkan data dokter baru");
        printf("\n\t13. ASSIGN_DOKTER: Menambahkan/melakukan assign dokter ke ruangan tertentu");
        printf("\n\t14. SAVE: Menyimpan data");
        printf("\n\t15. EXIT: Keluar dari program dan menyimpan data (jika diinginkan)");
        printf("\n");
    }

    printf("\nFootnote:");
    printf("\n\t1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar");
    printf("\n\t2. Jangan lupa untuk memasukkan input yang valid");
    printf("\n");
}