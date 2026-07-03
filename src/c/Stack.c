/* File : stack.h */
/* deklarasi stack yang diimplementasi dengan tabel kontigu dan ukuran sama */
/* TOP adalah alamat elemen puncak */
/* Implementasi dalam bahasa C dengan alokasi statik */
#include <global-var.h>
#include <Stack.h>

/* ************ Prototype ************ */
/* *** Konstruktor/Kreator *** */
void CreateEmpty(Stack *S)
{
    (*S).TOP = Nil;    
}
/* I.S. sembarang; */
/* F.S. Membuat sebuah stack S yang kosong berkapasitas MaxEl */
/* jadi indeksnya antara 0.. MaxEl */
/* Ciri stack kosong : TOP bernilai Nil */

/* ************ Predikat Untuk test keadaan KOLEKSI ************ */
boolean IsEmpty(Stack S)
{
    if(S.TOP == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* Mengirim true jika Stack kosong: lihat definisi di atas */
boolean IsFull(Stack S)
{
    if (S.TOP == MAX_MEDICINE-1)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/* Mengirim true jika tabel penampung nilai elemen stack penuh */

/* ************ Menambahkan sebuah elemen ke Stack ************ */
void Push(Stack *S, int X)
{
    if (!IsFull(*S))
    {
        if (IsEmpty(*S))
        {
            (*S).TOP = 0;
        }
        else
        {
            (*S).TOP += 1;
        }

        // strcpy((*S).T[(*S).TOP], X); // salin string
        (*S).T[(*S).TOP] = X;
    }
}

/* Pop */
void Pop(Stack *S, int *X)
{
    
    // strcpy(X, (*S).T[(*S).TOP]); // salin string ke variabel X
    // (*S).TOP -= 1;

    *X = (*S).T[(*S).TOP];
    // *X = (*S).T;
    (*S).TOP -= 1;
}

void displayStack(Stack S)
{
    int i;

    if (IsEmpty(S))
    {
        printf("Stack kosong!\n");
    }
    else
    {
        printf("Isi Lambung (dari TOP ke bawah):\n");
        for (i = S.TOP; i >= 0; i--) // Iterasi dari TOP ke indeks 0
        {
            printf("%d. %d\n", i+1, S.T[i]); // Cetak setiap elemen
        }
    }
}