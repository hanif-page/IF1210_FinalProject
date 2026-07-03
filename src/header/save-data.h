#ifndef SAVE_DATA_H
#define SAVE_DATA_H

#include <global-var.h>

void save_hospital_config(const char folderName[MAX_STRING]);
void save_user_data(const char folderName[MAX_STRING]);
void save_disease_data(const char *folderName);
void save_medicine_data(const char *folderName);
void save_medicine_disease_map(const char *folderName);
void save_data();

#endif