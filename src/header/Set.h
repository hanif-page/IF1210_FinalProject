#ifndef SET_H
#define SET_H

#include <UserData.h>
#include <UserDataList.h>

#define MAX_USER_DATA 9999
// #define MAX_STRING 250


typedef struct {
    char usernames[MAX_USER_DATA][MAX_STRING];
    int size;
    
} Set;

void init_item_set(Set *set); 
int is_item_set_contains(const Set *set, const char *username);
void item_set_add(Set *set, const char *username);

#endif
