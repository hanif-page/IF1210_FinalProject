#include <exit.h>
#include <global-var.h>
#include <save-data.h>

void exit_program()
{
    print_goodbye_logo();
    char input;

    printf("\nApakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
    scanf(" %c", &input);

    while (input != 'y' && input != 'Y' && input != 'n' && input != 'N') {
        printf("Input tidak valid. Silakan ulangi.\n");
        printf("\nApakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf(" %c", &input);
    }

    if (input == 'y' || input == 'Y') {
        // saving process

        // calling the save_data()
        save_data();
    }

    clear_saved_data();

    isExit = true;
}

void clear_saved_data()
{
    // use the free functionalityx

    free(userList.buffer);
    free(diseaseList.buffer);
    free(medicineList.buffer);
    free(hospital.rooms);
    free(hospital.inventories);
    free(hospital.patientWithConsumedMedicine);
}