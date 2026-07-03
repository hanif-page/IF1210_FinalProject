#ifndef CHECK_FOLDER_DIRECTORY_H
#define CHECK_FOLDER_DIRECTORY_H

#include <global-var.h>

boolean is_folder_exists(const char *folderName[MAX_STRING]);
boolean is_folder_exists_with_files(const char *folderName, const char *files[], int num_files);
void create_new_folder(const char *folderName);
void check_folder_availability(const int argc, const char *argv[]);

#endif