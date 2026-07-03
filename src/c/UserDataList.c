#include <global-var.h>
#include <UserDataList.h>
#include <UserData.h>
#include <cari-user.h>

// this ADT is not used yet (it will affect too much part in the codebase. The code will be revised to use this ADT after the 1st milestone submission)

/* ********** CONSTRUCTOR ********** */
void init_user_list(UserDataList *l) {
    l->buffer = (UserData*)malloc(MAX_USER_DATA * sizeof(UserData));
    l->nEff = 0;
    l->capacity = MAX_USER_DATA;
}

void destroy_user_list(UserDataList *l) {
    free(l->buffer);
    l->nEff = 0;
    l->capacity = 0;
}

/* ********** SELECTORS ********** */
int get_length(UserDataList l) {
    return l.nEff;
}

UserData get_first_index(UserDataList l) {
    return l.buffer[0];
}

UserData get_last_index(UserDataList l) {
    return l.buffer[l.nEff - 1];
}

/* ********** INDEX VALIDATION ********** */
boolean is_index_valid(UserDataList l, int i) {
    return (i >= IDX_MIN && i < l.capacity);
}

boolean is_index_effective(UserDataList l, int i) {
    return (i >= IDX_MIN && i < l.nEff);
}

/* ********** EMPTY/FULL TEST ********** */
boolean is_user_data_list_empty(UserDataList l) {
    return (l.nEff == 0);
}

boolean is_user_data_list_full(UserDataList l) {
    return (l.nEff == l.capacity);
}

/* ********** INPUT/OUTPUT ********** */
void print_user_data_list(UserDataList l) {
    for (int i = 0; i < l.nEff; i++) {
        // Assuming you have a function to print UserData
        print_user_data(&l.buffer[i]);
        printf("\n");
    }
}

/* ********** SEARCHING ********** */
int get_index_from_userID(UserDataList l, int userId) {
    for (int i = 0; i < l.nEff; i++) {
        if (l.buffer[i].id == userId) {
            return i;
        }
    }
    return IDX_UNDEF;
}

int get_highest_user_id() {

    if(userList.nEff > 0){
        // Create a copy of the user list to sort
        UserData* sortedUsers = malloc(userList.nEff * sizeof(UserData));
        if (sortedUsers == NULL) {
            printf("Error: Memory allocation failed\n");
            return;
        }
        
        memcpy(sortedUsers, userList.buffer, userList.nEff * sizeof(UserData));
        sequential_sort(sortedUsers, userList.nEff, compare_by_id_desc);
        // the sortedUsers is sorted.
    
        return sortedUsers[0].id;
    }
    return IDX_UNDEF;
}

/* ********** COPY OPERATION ********** */
void copy_user_data_list(UserDataList inp, UserDataList *out) {
    init_user_list(out);
    out->nEff = inp.nEff;
    
    for (int i = 0; i < inp.nEff; i++) {
        out->buffer[i] = inp.buffer[i];
    }
}

/* ********** SORTING ********** */
void sort_user_data_list_from_id(UserDataList *l, boolean asc) {
    for(int i = 0; i < l->nEff; i++){
        for(int j = i+1; j < l->nEff; j++){
            if((asc && l->buffer[i].id > l->buffer[j].id) || (!asc && l->buffer[i].id < l->buffer[j].id)){
                // swap
                UserData temp = l->buffer[i];
                l->buffer[i] = l->buffer[j];
                l->buffer[j] = temp;
            }
        }
    }
}

/* ********** ADD/REMOVE OPERATIONS ********** */
void insert_last_user_data(UserDataList *l, UserData val) {
    if (is_user_data_list_full(*l)) {
        // Auto-expand if full
        expand_user_data_list(l, l->capacity > 0 ? l->capacity : 1);
    }
    l->buffer[l->nEff++] = val;
}

void delete_last_user_data(UserDataList *l, UserData *val) {
    *val = l->buffer[--l->nEff];
}

/* ********** RESIZE OPERATIONS ********** */
void expand_user_data_list(UserDataList *l, int num) {
    int newCapacity = l->capacity + num;
    UserData *newBuffer = (UserData*)realloc(l->buffer, newCapacity * sizeof(UserData));
    
    l->buffer = newBuffer;
    l->capacity = newCapacity;
}

void shrink_user_data_list(UserDataList *l, int num) {
    int newCapacity = l->capacity - num;
    if (newCapacity < l->nEff) {
        newCapacity = l->nEff;
    }
    
    UserData *newBuffer = (UserData*)realloc(l->buffer, newCapacity * sizeof(UserData));
    
    l->buffer = newBuffer;
    l->capacity = newCapacity;
}

void compress_user_data_list(UserDataList *l) {
    shrink_user_data_list(l, l->capacity - l->nEff);
}