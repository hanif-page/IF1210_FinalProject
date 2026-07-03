#include <Set.h>
#include <global-var.h>

// implementing a self-made to_lower function

void init_item_set(Set *set) {
    if (set) {
        set->size = 0;
    }
}

static char to_lower(char c) {
    // Check if character is uppercase (A-Z)
    if (c >= 'A' && c <= 'Z') {
        // Convert to lowercase using ASCII values
        return c + ('a' - 'A');
    }
    return c;
}


static void string_to_lower(char *dest, const char *src) {
    if (!dest || !src) return;
    
    while (*src) {
        *dest++ = to_lower((unsigned char)*src++);
    }
    *dest = '\0';
}

int is_item_set_contains(const Set *set, const char *username) {
    if (!set || !username) return false;
    
    char lower_input[MAX_STRING];
    string_to_lower(lower_input, username);
    
    for (int i = 0; i < set->size; i++) {
        char lower_set[MAX_STRING];
        string_to_lower(lower_set, set->usernames[i]);
        
        if (strcmp(lower_set, lower_input) == 0) {
            return true;
        }
    }
    return false;
}

void item_set_add(Set *set, const char *username) {
    if (!set || !username || set->size >= MAX_USER_DATA) return;
    if (is_item_set_contains(set, username)) return;
    
    strncpy(set->usernames[set->size], username, MAX_STRING - 1);
    set->usernames[set->size][MAX_STRING - 1] = '\0';
    set->size++;
}

void print_item_set(const Set *set) {
    if (!set) return;
    
    printf("Set (%d unique usernames):\n", set->size);
    for (int i = 0; i < set->size; i++) {
        printf("- %s\n", set->usernames[i]);
    }
}