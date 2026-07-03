#ifndef LUPA_PASSWORD_USER_H
#define LUPA_PASSWORD_USER_H

#include "userData.h"
#include "global-var.h"
// Fungsi untuk melakukan encoding run-length dari string input
void runLengthEncode(const char* input, char* output);

// Fungsi utama untuk fitur lupa password
void lupa_password(void);

#endif
