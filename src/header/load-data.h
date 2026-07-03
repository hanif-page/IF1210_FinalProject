#ifndef LOAD_DATA_H
#define LOAD_DATA_H

#include <UserData.h>
#include <global-var.h>

// code
static int is_space(char c);
static int is_digit(char c);
void parse_csv_line(char *line, char **fields, int *num_fields);
void parse_user_data(char **fields, int num_fields, UserData *user);
void print_user_data(UserData *user);
void parse_doctor_username();
static int read_line(FILE *file, char *buffer, int maxLen);
static int parse_ints(char *str, int *values, int maxCount);
void load_hospital_config(const char folderName[MAX_STRING]);
void load_user_data(const char folderName[MAX_STRING]);
void load_disease_data(const char *folderName);
void load_medicine_data(const char *folderName);
void load_data(char folderName[MAX_STRING]);

#endif