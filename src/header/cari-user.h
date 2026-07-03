// search-user.h
#ifndef CARI_USER_H
#define CARI_USER_H

#include <UserData.h>

void clear_input_buffer();

void get_string_input(const char *prompt, char *output, int max_len);
int get_int_input(const char *prompt, int min, int max);
int get_int_input_in_range(const char *prompt, int min, int max);
void search_user_by_id_or_name(const char* role, const char* role_label,
                                void (*print_header)(), void (*print_result)(UserData));
UserData binary_search_by_id(int id);
UserData sequential_search_by_name(const char* name);
void search_patient_by_disease(const char* disease, UserData** result, int* count);
int compare_by_id_asc(const void* a, const void* b);
int compare_by_id_desc(const void* a, const void* b);
int compare_by_name_asc(const void* a, const void* b);
int extract_number_from_username(const char* username);
int compare_by_name_desc(const void* a, const void* b);
void print_user_table_header();
void print_patient_table_header();
void print_doctor_table_header();
void print_user_result(UserData user);
void print_patient_result(UserData patient);
void search_user();
void search_patient();
void search_doctor();

#endif
