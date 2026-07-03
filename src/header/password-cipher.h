#ifndef PASSWORD_CIPHER_H
#define PASSWORD_CIPHER_H

#include <global-var.h>

#define MAX_PASSWORD_LEN 250

// Encrypts plaintext using Caesar cipher
// Returns dynamically allocated string (must be freed by caller)
char* encrypt_password(const char* plaintext, int shift);

// Decrypts ciphertext using Caesar cipher
// Returns dynamically allocated string (must be freed by caller)
char* decrypt_password(const char* ciphertext, int shift);

// Compares plaintext with encrypted password
// Returns 1 if match, 0 if not match
boolean is_password_matched(const char* plaintext, const char* encrypted, int shift);

#endif