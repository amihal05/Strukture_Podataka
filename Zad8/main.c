#include <stdio.h>
#include <stdlib.h>

typedef struct Cvor {
    int podatak;
    struct Cvor* lijevo;
    struct Cvor* desno;
} Cvor;

// Kreiranje novog cvora
Cvor* noviCvor(int podatak) {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }

    novi->podatak = podatak;
    novi->lijevo = NULL;
    novi->desno = NULL;

    return novi;
}

// Umetanje elementa u binarno stablo pretrazivanja
Cvor* umetni(Cvor* korijen, int podatak) {
    if (korijen == NULL)
        return noviCvor(podatak);

    if (podatak < korijen->podatak)
        korijen->lijevo = umetni(korijen->lijevo, podatak);

    else if (podatak > korijen->podatak)
        korijen->desno = umetni(korijen->desno, podatak);

    else
        printf("Element vec postoji u stablu!\n");

    return korijen;
}

// Inorder: lijevo - korijen - desno
void inorder(Cvor* korijen) {
    if (korijen == NULL)
        return;

    inorder(korijen->lijevo);
    printf("%d ", korijen->podatak);
    inorder(korijen->desno);
}

// Preorder: korijen - lijevo - desno
void preorder(Cvor* korijen) {
    if (korijen == NULL)
        return;

    printf("%d ", korijen->podatak);
    preorder(korijen->lijevo);
    preorder(korijen->desno);
}

// Postorder: lijevo - desno - korijen
void postorder(Cvor* korijen) {
    if (korijen == NULL)
        return;

    postorder(korijen->lijevo);
    postorder(korijen->desno);
    printf("%d ", korijen->podatak);
}

// Level order pomocu reda
void levelOrder(Cvor* korijen) {
    if (korijen == NULL) {
        printf("Stablo je prazno!\n");
        return;
    }

    Cvor** red = NULL;
    int pocetak = 0, kraj = 0;
    int kapacitet = 10;

    red = (Cvor**)malloc(kapacitet * sizeof(Cvor*));

    if (red == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    red[kraj++] = korijen;

    while (pocetak < kraj) {
        Cvor* trenutni = red[pocetak++];

        printf("%d ", trenutni->podatak);

        if (trenutni->lijevo != NULL) {
            if (kraj == kapacitet) {
                kapacitet *= 2;
                Cvor** noviRed = realloc(
                    red, kapacitet * sizeof(Cvor*)
                );

                if (noviRed == NULL) {
                    free(red);
                    printf("\nGreska pri alokaciji memorije!\n");
                    return;
                }

                red = noviRed;
            }

            red[kraj++] = trenutni->lijevo;
        }

        if (trenutni->desno != NULL) {
            if (kraj == kapacitet) {
                kapacitet *= 2;
                Cvor** noviRed = realloc(
                    red, kapacitet * sizeof(Cvor*)
                );

                if (noviRed == NULL) {
                    free(red);
                    printf("\nGreska pri alokaciji memorije!\n");
                    return;
                }

                red = noviRed;
            }

            red[kraj++] = trenutni->desno;
        }
    }

    printf("\n");
    free(red);
}

// Pronalaženje elementa u stablu
Cvor* pronadji(Cvor* korijen, int podatak) {
    if (korijen == NULL || korijen->podatak == podatak)
        return korijen;

    if (podatak < korijen->podatak)
        return pronadji(korijen->lijevo, podatak);

    return pronadji(korijen->desno, podatak);
}

// Pronalaženje najmanjeg elementa u stablu
Cvor* najmanji(Cvor* korijen) {
    while (korijen != NULL && korijen->lijevo != NULL)
        korijen = korijen->lijevo;

    return korijen;
}

// Brisanje elementa iz stabla
Cvor* obrisi(Cvor* korijen, int podatak) {
    if (korijen == NULL) {
        printf("Element nije pronadjen!\n");
        return NULL;
    }

    if (podatak < korijen->podatak) {
        korijen->lijevo = obrisi(korijen->lijevo, podatak);
    }
    else if (podatak > korijen->podatak) {
        korijen->desno = obrisi(korijen->desno, podatak);
    }
    else {
        // Slucaj 1: Cvor nema djece
        if (korijen->lijevo == NULL &&
            korijen->desno == NULL) {
            free(korijen);
            return NULL;
        }

        // Slucaj 2: Cvor ima samo desno dijete
        else if (korijen->lijevo == NULL) {
            Cvor* temp = korijen->desno;
            free(korijen);
            return temp;
        }

        // Cvor ima samo lijevo dijete
        else if (korijen->desno == NULL) {
            Cvor* temp = korijen->lijevo;
            free(korijen);
            return temp;
        }

        // Slucaj 3: Cvor ima oba djeteta
        else {
            Cvor* temp = najmanji(korijen->desno);

            korijen->podatak = temp->podatak;

            korijen->desno = obrisi(
                korijen->desno, temp->podatak
            );
        }
    }

    return korijen;
}

// Oslobadjanje cijelog stabla
void oslobodi(Cvor* korijen) {
    if (korijen == NULL)
        return;

    oslobodi(korijen->lijevo);
    oslobodi(korijen->desno);
    free(korijen);
}

// Glavni program
int main() {
    Cvor* korijen = NULL;
    int izbor, broj;

    do {
        printf("\n===== BINARNO STABLO PRETRAZIVANJA =====\n");
        printf("1. Unos novog elementa\n");
        printf("2. Ispis inorder\n");
        printf("3. Ispis preorder\n");
        printf("4. Ispis postorder\n");
        printf("5. Ispis level order\n");
        printf("6. Brisanje elementa\n");
        printf("7. Pronalaženje elementa\n");
        printf("8. Izlaz\n");
        printf("Izbor: ");

        if (scanf("%d", &izbor) != 1) {
            printf("Neispravan unos!\n");
            break;
        }

        switch (izbor) {
        case 1:
            printf("Unesite broj: ");
            if (scanf("%d", &broj) != 1)
                break;

            korijen = umetni(korijen, broj);
            break;

        case 2:
            printf("Inorder: ");
            inorder(korijen);
            printf("\n");
            break;

        case 3:
            printf("Preorder: ");
            preorder(korijen);
            printf("\n");
            break;

        case 4:
            printf("Postorder: ");
            postorder(korijen);
            printf("\n");
            break;

        case 5:
            printf("Level order: ");
            levelOrder(korijen);
            break;

        case 6:
            printf("Unesite element za brisanje: ");
            if (scanf("%d", &broj) != 1)
                break;

            if (pronadji(korijen, broj) == NULL)
                printf("Element nije pronadjen!\n");
            else {
                korijen = obrisi(korijen, broj);
                printf("Element je obrisan.\n");
            }
            break;

        case 7:
            printf("Unesite element za pronalazenje: ");
            if (scanf("%d", &broj) != 1)
                break;

            if (pronadji(korijen, broj) != NULL)
                printf("Element %d postoji u stablu.\n", broj);
            else
                printf("Element %d ne postoji u stablu.\n", broj);
            break;

        case 8:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Neispravan izbor!\n");
        }

    } while (izbor != 8);

    oslobodi(korijen);

    return 0;
}
