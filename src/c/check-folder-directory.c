#include <global-var.h>
#include <check-folder-directory.h>

boolean is_folder_exists(const char *folderName[MAX_STRING]){
    FILE *file;
    char test_file[MAX_STRING];
    
    // Cross-platform path separator (works on both Windows and Unix)
    snprintf(test_file, sizeof(test_file), "../data/%s/.temp_check", folderName);
    
    file = fopen(test_file, "w");
    if (file) {
        fclose(file);
        remove(test_file); // Delete temp file
        return true; // Directory exists and is writable
    }
    return false; // Directory doesn't exist or isn't writable
}

boolean is_folder_exists_with_files(const char *folderName, const char *files[], int num_files){
    FILE *file;
    char full_path[1024];
    
    for (int i = 0; i < num_files; i++) {
        snprintf(full_path, sizeof(full_path), "../data/%s/%s", folderName, files[i]);
        file = fopen(full_path, "r");
        if (!file) {
            return false; // File doesn't exist
        }
        fclose(file);
    }
    return true; // All files exist
}

void create_new_folder(const char *folderName) {
    #ifdef _WIN32
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "mkdir \"../data/%s\" 2> nul", folderName); // Windows
    #else
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "mkdir -p \"../data/%s\" 2> /dev/null", folderName); // Unix/Linux/macOS
    #endif
    
    system(cmd); // Execute command
}

void check_folder_availability(const int argc, const char *argv[]){
    // required files
    const char *files[] = {"user.csv", "penyakit.csv", "obat.csv", "obat_penyakit.csv", "config.txt"};
    int num_files = 5;

    if(argc == 1){
        printf("Tidak ada nama folder yang diberikan!\n");
        printf("Usage : ./build/main <<nama_folder>>\n");
        isExit = true;
        return false;
    }
    else if(!is_folder_exists(argv[1])){
        printf("Folder \"%s\" tidak ditemukan.\n", argv[1]);
        isExit = true;
        return false;
    }

    if(!is_folder_exists_with_files(argv[1], files, num_files)){
        printf("Folder \"%s\" memiliki komponen file yang tidak lengkap.\n", argv[1]);
        isExit = true;
        return false;
    }
}