#ifndef USER_DATA_LIST_H
#define USER_DATA_LIST_H

#include <boolean.h>
#include <UserData.h>  // Assuming you have a UserData type defined

/* Index definitions */
#define IDX_MIN 0
#define IDX_UNDEF -1
#define MAX_USER_DATA 9999
// #define MAX_STRING 250

/* Type definitions */
typedef UserData ElType;  // Element type is now UserData

typedef struct {
    UserData *buffer;  // Array of UserData
    int nEff;          // Number of effective elements
    int capacity;      // Current capacity
} UserDataList;

/* ********** SELECTORS ********** */
#define NEFF(l) (l).nEff
// #define BUFFER(l) (l).buffer
#define ELMT(l, i) (l).buffer[i]
#define CAPACITY(l) (l).capacity

/* ********** CONSTRUCTOR ********** */
void init_user_list(UserDataList *l);

void destroy_user_list(UserDataList *l);
/* I.S. l defined */
/* F.S. l returned to system, CAPACITY(l)=0; NEFF(l)=0 */

/* ********** SELECTORS ********** */
int get_length(UserDataList l);
/* Returns number of effective elements */
/* Returns 0 if list is empty */

UserData get_first_index(UserDataList l);
/* Precondition: List not empty */
/* Returns index of first element */

UserData get_last_index(UserDataList l);
/* Precondition: List not empty */
/* Returns index of last element */

/* ********** INDEX VALIDATION ********** */
boolean is_index_valid(UserDataList l, int i);
/* Returns true if i is valid index for capacity */

boolean is_index_effective(UserDataList l, int i);
/* Returns true if i is defined index (0..NEFF(l)-1) */

/* ********** EMPTY/FULL TEST ********** */
boolean is_user_data_list_empty(UserDataList l);
/* Returns true if list is empty */

boolean is_user_data_list_full(UserDataList l);
/* Returns true if list is full */

/* ********** INPUT/OUTPUT ********** */
void read_user_data_list(UserDataList *l);
/* I.S. l allocated */
/* F.S. l defined with user input */

void print_user_data_list(UserDataList l);
/* Prints list contents in format: [user1,user2,...] */

/* ********** SEARCHING ********** */
int get_index_from_userID(UserDataList l, int userId);
/* Returns index of user with given ID or IDX_UNDEF if not found */

int get_highest_user_id();
// Returns the ID of the user with the highest ID or IDX_UNDEX if not found

/* ********** COPY OPERATION ********** */
void copy_user_data_list(UserDataList lIn, UserDataList *lOut);
/* Copies lIn to lOut */

/* ********** SORTING ********** */
void sort_user_data_list_from_id(UserDataList *l, boolean asc);
/* Sorts list using provided comparison function */

/* ********** ADD/REMOVE OPERATIONS ********** */
void insert_last_user_data(UserDataList *l, UserData val);
/* Adds user at end of list */

void delete_last_user_data(UserDataList *l, UserData *val);
/* Removes last user from list */

/* ********** RESIZE OPERATIONS ********** */
void expand_user_data_list(UserDataList *l, int num);
/* Increases capacity by num */

void shrink_user_data_list(UserDataList *l, int num);
/* Decreases capacity by num */

void compress_user_data_list(UserDataList *l);
/* Makes capacity equal to nEff */

#endif