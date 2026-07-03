// view-user.h
#ifndef VIEW_USER_H
#define VIEW_USER_H

#include <cari-user.h>
#include <UserData.h>

void print_all_users_table_header();
void print_all_users_result(UserData user);
void print_doctor_result(UserData doctor);
void view_all_users();
void view_patients();
void view_doctors();

#endif