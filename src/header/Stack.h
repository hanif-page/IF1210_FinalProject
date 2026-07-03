#ifndef STACK_H
#define STACK_H

/* File : stack.h */
/* deklarasi stack yang diimplementasi dengan tabel kontigu dan ukuran sama */
/* TOP adalah alamat elemen puncak */
/* Implementasi dalam bahasa C dengan alokasi statik */
#include <boolean.h>

#define Nil -1
#define MAX_MEDICINE 300

// typedef char infotype[MaxStr];
typedef int address;   /* indeks tabel */

typedef struct { 
  int T[MAX_MEDICINE]; /* tabel penyimpan elemen */
  address TOP;  /* alamat TOP: elemen puncak */
} Stack;


/* Definisi akses dengan Selektor : Set dan Get */
#define Top(S) (S).TOP
#define InfoTop(S) (S).T[(S).TOP]

/* ************ Prototype ************ */
/* *** Konstruktor/Kreator *** */
void CreateEmpty(Stack *S);
boolean IsEmpty(Stack S);
boolean IsFull(Stack S);
void Push(Stack *S, int X);
void Pop(Stack *S, int *X);
void displayStack(Stack S);

#endif