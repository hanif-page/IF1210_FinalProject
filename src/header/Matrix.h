#ifndef MATRIX_H
#define MATRIX_H

#include <Room.h>

typedef struct {
    Room **data; // 2D array of rooms
    int rows; // Number of rows (height)
    int cols; // Number of columns (width)
    // for current use, the rows and cols are constant based from the config.txt file
} Matrix;

// Creates a new matrix of rooms
Matrix* create_matrix(int rows, int cols);

// Frees matrix memory
void destroy_matrix(Matrix *matrix);

// Gets a room at specific position (bounds-checked)
Room* get_matrix_item(Matrix *matrix, int row, int col);

// Sets a room at specific position (bounds-checked)
void set_matrix_item(Matrix *matrix, int row, int col, Room *room);

// Prints matrix layout (for debugging)
void print_matrix(Matrix *matrix);

#endif