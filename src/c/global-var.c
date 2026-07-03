#include <global-var.h>
#include <UserData.h>
#include <stdlib.h>
#include <Set.h>
#include <HospitalConfig.h>
#include <UserDataList.h>

#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define CYAN    "\033[1;36m"
#define YELLOW  "\033[1;33m"
#define MAGENTA "\033[1;35m"

void print_hello_logo() {
    printf(CYAN);
    printf("\n _   _      _ _        \n");
    printf("| | | | ___| | | ___   \n");
    printf("| |_| |/ _ \\ | |/ _ \\  \n");
    printf("|  _  |  __/ | | (_) | \n");
    printf("|_| |_|\\___|_|_|\\___/  \n");
    printf(RESET);
}

void print_wrong_logo() {
    printf(RED);
    printf("       _______       \n");
    printf("     /         \\     \n");
    printf("    /  /\\   /\\  \\    \n");
    printf("   |  |  \\ /  |  |   \n");
    printf("   |  |   X   |  |   \n");
    printf("   |  |  / \\  |  |   \n");
    printf("    \\  \\/   \\/  /    \n");
    printf("     \\_______/      \n");
    printf(RESET);
}


void print_goodbye_logo() {
    printf(MAGENTA);
    printf("\n  ____                 _ _            \n");
    printf(" / ___| ___   ___   __| | | ___ _ __  \n");
    printf("| |  _ / _ \\ / _ \\ / _` | |/ _ \\ '__| \n");
    printf("| |_| | (_) | (_) | (_| | |  __/ |    \n");
    printf(" \\____|\\___/ \\___/ \\__,_|_|\\___|_|    \n");
    printf(RESET);
}
void print_forgot_logo() {
    printf(YELLOW);
    printf("  ______             _        _   \n");
    printf(" |  ____|           | |      | |  \n");
    printf(" | |__  __  ___ __ _| |_ __ _| |__   ___  \n");
    printf(" |  __| \\ \\/ / '__| | __/ _` | '_ \\ / _ \\ \n");
    printf(" | |____ >  <| |  | | || (_| | |_) | (_) |\n");
    printf(" |______/_/\\_\\_|  |_|\\__\\__,_|_.__/ \\___/ \n");
    printf("      Did you forget something? 🤔       \n");
    printf(RESET);
}

void print_adit_tolongin_logo() {
    printf(GREEN);
    printf("\n");
    printf("                      \"Adit, tolongin Dit! 😅\"\n");
    printf(RESET);
}

void print_two_eyes() {
    printf(YELLOW);
    printf("   ___     ___   \n");
    printf("  (o o)   (o o)  \n");
    printf(" (  V  ) (  V  ) \n");
    printf("  \\___/   \\___/  \n");
    printf(RESET);
}
void print_one_eye() {
    printf(YELLOW);
    printf("      ___    \n");
    printf("     (o o)   \n");
    printf("    (  V  )  \n");
    printf("     \\___/   \n");
    printf(RESET);
}
void print_magnifying_glass() {
    printf(GREEN);
    printf("      ____  \n");
    printf("     / __ \\ \n");
    printf("    / /  \\_\\\n");
    printf("   | |     |\n");
    printf("    \\ \\__/ /  \n");
    printf("     \\____/   \n");
    printf("       ||     \n");
    printf("       ||     \n");
    printf("      //      \n");
    printf("     ||       \n");
    printf("     ()       \n");
    printf(RESET);
}
void print_two_health_plus() {
    printf(GREEN);
    printf("\n");
    printf("   +++++     +++++   \n");
    printf("   +++++     +++++   \n");
    printf("   ++ ++     ++ ++   \n");
    printf("+++++++++   +++++++++\n");
    printf("   ++ ++     ++ ++   \n");
    printf("   +++++     +++++   \n");
    printf("   +++++     +++++   \n");
    printf(RESET);
}

void print_thinking_logo() {
    printf(YELLOW);
    printf("     (•_•)      \n");
    printf("    <)   )╯     \n");
    printf("     /   \\      \n");
    printf("                \n");
    printf("   Thinking... 💭\n");
    printf(RESET);
}

void print_healing_logo() {
    printf(GREEN);
    printf("\n");
    printf("       +           +           +       \n");
    printf("         +     Healing...     +        \n");
    printf("       +           +           +       \n");
    printf(RESET);
}

void print_arrow_to_house_question() {
    printf(RED);
    printf("     --->           \n");
    printf("                   ?\n");
    printf("               _____ \n");
    printf("              /     \\\n");
    printf("             /_______\\\n");
    printf("             |  _  _ |\n");
    printf("             | | || ||\n");
    printf("             | | || ||\n");
    printf("             |_|_||_||\n");
    printf(RESET);
}
void print_list_logo() {
    printf(GREEN);
    printf("   ________       \n");
    printf("  |        |      \n");
    printf("  |  ✓ Item 1 |   \n");
    printf("  |  ✓ Item 2 |   \n");
    printf("  |  ✓ Item 3 |   \n");
    printf("  |________|      \n");
    printf(RESET);
}

void print_queue_logo() {
    printf(GREEN);
    printf(" ┌───┬───┬───┬───┐\n");
    printf(" │ A │ B │ C │ D │  →?\n");
    printf(" └───┴───┴───┴───┘\n");
    printf("Front           Rear\n");
    printf(RESET);
}

void print_undo_logo() {
    printf(GREEN);
    printf("        ____       \n");
    printf("       / __ \\___   \n");
    printf("  ←---< /  \\___/   \n");
    printf("       \\____/      \n");
    printf(RESET);
}

void print_drink_logo() {
    printf(GREEN);
    printf("     ______      \n");
    printf("    /      \\     \n");
    printf("   |  ----  |    \n");
    printf("   | |    | |    \n");
    printf("   | |    | |    \n");
    printf("   | |____| |    \n");
    printf("   |________|    \n");
    printf("     \\____/      \n");
    printf("      ||         \n");
    printf("      ||         \n");
    printf("     /__\\        \n");
    printf(RESET);
}

boolean isExit = false; // initial value. Set isExit = 1 if we want the program to be terminated

DiseaseList diseaseList; 
Medicines medicineList;
UserDataList userList; 
// when the program initially run, we set the data empty (this action executed in main.c)
UserData currentUser; // initializing currentUser value at the main.c because the create_user() function call is not allowed in a constant expression
Set doctorSet;
Set patientSet;
Set managerSet;
Hospital hospital;
DiseaseMedicineMap diseaseToMedicineMap;

void sequential_sort(UserData *array, int count, int (*cmp)(const void *, const void *)) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (cmp(&array[j], &array[j + 1]) > 0) {
                UserData temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

