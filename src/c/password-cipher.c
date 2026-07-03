#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <password-cipher.h>
#include <global-var.h>

static char caesar_shift(char c, int shift) {
    if (c >= 'a' && c <= 'z') {
        return 'a' + (c - 'a' + shift) % 26;
    } else if (c >= 'A' && c <= 'Z') {
        return 'A' + (c - 'A' + shift) % 26;
    } else if (c >= '0' && c <= '9') {
        return '0' + (c - '0' + shift) % 10;
    }
    return c; // Don't shift special characters
}

char* encrypt_password(const char* plaintext, int shift) {
    if (plaintext == NULL || strlen(plaintext) > MAX_STRING) {
        return NULL;
    }

    char* result = malloc(MAX_STRING + 1);
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; plaintext[i] != '\0'; i++) {
        result[i] = caesar_shift(plaintext[i], shift);
    }
    result[strlen(plaintext)] = '\0';

    return result;
}

char* decrypt_password(const char* ciphertext, int shift) {
    return encrypt_password(ciphertext, -shift); // Decryption is inverse of encryption
}

boolean is_password_matched(const char* plaintext, const char* encrypted, int shift) {
    if (plaintext == NULL || encrypted == NULL) {
        return false;
    }

    char* test_encrypted = encrypt_password(plaintext, shift);
    if (test_encrypted == NULL) {
        return false;
    }

    boolean result = (strcmp(test_encrypted, encrypted) == 0) ? true : false;
    free(test_encrypted);
    return result;
}