#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

typedef struct Cvor {
    int broj;
    struct Cvor* lijevo;
    struct Cvor* desno;
} Cvor;

// a) Umetanje elementa u binarno stablo
Cvor* insert(Cvor* korijen, int broj)
{
    if (korijen == NULL) {
        Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

        if (novi == NULL) {
            printf("Greska pri alokaciji memorije!\n");
            return NULL;
        }

        novi->broj = broj;
        novi->lijevo = NULL;
        novi->desno = NULL;

        return novi;
    }

    if (broj >= korijen->broj)
        korijen->lijevo = insert(korijen->lijevo, broj);
    else
        korijen->desno = insert(korijen->desno, broj);

    return korijen;
}

// Inorder ispis
void inorder(Cvor* korijen)
{
    if (korijen == NULL)
        return;

    inorder(korijen->lijevo);
    printf("%d ", korijen->broj);
    inorder(korijen->desno);
}

// Ispis inorder u datoteku
void inorderDatoteka(Cvor* korijen, FILE* dat)
{
    if (korijen == NULL)
        return;

    inorderDatoteka(korijen->lijevo, dat);
    fprintf(dat, "%d ", korijen->broj);
    inorderDatoteka(korijen->desno, dat);
}

// b) Zamjena svakog elementa sumom njegovih potomaka
int replace(Cvor* korijen)
{
    if (korijen == NULL)
        return 0;

    // Suma lijevog i desnog podstabla
    int lijevaSuma = replace(korijen->lijevo);
    int desnaSuma = replace(korijen->desno);

    // Spremanje stare vrijednosti
    int stariBroj = korijen->broj;

    // Zamjena vrijednosti sumom potomaka
    korijen->broj = lijevaSuma + desnaSuma;

    // Vraca sumu svih elemenata podstabla prije zamjene
    return stariBroj + lijevaSuma + desnaSuma;
}

// Oslobadanje memorije
void oslobodi(Cvor* korijen)
{
    if (korijen == NULL)
        return;

    oslobodi(korijen->lijevo);
    oslobodi(korijen->desno);

    free(korijen);
}

int main()
{
    Cvor* korijen = NULL;
    int i, broj;

    int niz[N] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 };

    FILE* dat;

    // c) Generiranje slucajnih brojeva
    srand((unsigned)time(NULL));

    printf("Generirani brojevi:\n");

    for (i = 0; i < N; i++) {
        broj = rand() % 81 + 10;

        printf("%d ", broj);

        korijen = insert(korijen, broj);
    }

    // a) Formirano binarno stablo
    printf("\n\nInorder prolazak prije zamjene:\n");
    inorder(korijen);

    // Upis inorder prolaska u datoteku
    dat = fopen("prije.txt", "w");

    if (dat == NULL) {
        printf("\nGreska pri otvaranju datoteke!\n");
        oslobodi(korijen);
        return 1;
    }

    inorderDatoteka(korijen, dat);
    fclose(dat);

    // b) Zamjena vrijednosti u stablu
    replace(korijen);

    printf("\n\nInorder prolazak nakon zamjene:\n");
    inorder(korijen);

    // Upis novog inorder prolaska u datoteku
    dat = fopen("poslije.txt", "w");

    if (dat == NULL) {
        printf("\nGreska pri otvaranju datoteke!\n");
        oslobodi(korijen);
        return 1;
    }

    inorderDatoteka(korijen, dat);
    fclose(dat);

    printf("\n\nPodaci su spremljeni u datoteke prije.txt i poslije.txt.\n");

    oslobodi(korijen);

    return 0;
}
