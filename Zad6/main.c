#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl {
    char naziv[50];
    int kolicina;
    float cijena;
    struct Artikl* sljedeci;
} Artikl;

typedef struct Racun {
    char datum[11];
    Artikl* artikli;
    struct Racun* sljedeci;
} Racun;

// Umetanje artikla sortirano po nazivu
void umetniArtikl(Artikl** glava, Artikl* novi) {

    Artikl* p = *glava;
    Artikl* prethodni = NULL;

    while (p != NULL &&
        strcmp(p->naziv, novi->naziv) < 0) {

        prethodni = p;
        p = p->sljedeci;
    }

    novi->sljedeci = p;

    if (prethodni == NULL)
        *glava = novi;
    else
        prethodni->sljedeci = novi;
}

// Umetanje racuna sortirano po datumu
void umetniRacun(Racun** glava, Racun* novi) {

    Racun* p = *glava;
    Racun* prethodni = NULL;

    while (p != NULL &&
        strcmp(p->datum, novi->datum) < 0) {

        prethodni = p;
        p = p->sljedeci;
    }

    novi->sljedeci = p;

    if (prethodni == NULL)
        *glava = novi;
    else
        prethodni->sljedeci = novi;
}

// Ucitavanje artikala iz datoteke racuna
void ucitajArtikle(FILE* f, Artikl** glava) {

    char red[150];

    while (fgets(red, sizeof(red), f) != NULL) {

        Artikl* novi = malloc(sizeof(Artikl));

        if (novi == NULL)
            return;

        if (sscanf(red, " %49[^,], %d, %f",
            novi->naziv,
            &novi->kolicina,
            &novi->cijena) != 3) {

            free(novi);
            continue;
        }

        novi->sljedeci = NULL;

        umetniArtikl(glava, novi);
    }
}

// Ucitavanje svih racuna
void ucitajRacune(Racun** glava) {

    FILE* f = fopen("racuni.txt", "r");

    if (f == NULL) {
        printf("Greska pri otvaranju racuni.txt!\n");
        return;
    }

    char nazivDatoteke[100];

    while (fscanf(f, "%99s", nazivDatoteke) == 1) {

        FILE* racunFile = fopen(nazivDatoteke, "r");

        if (racunFile == NULL) {
            printf("Ne mogu otvoriti %s\n",
                nazivDatoteke);
            continue;
        }

        Racun* novi = malloc(sizeof(Racun));

        if (novi == NULL) {
            fclose(racunFile);
            break;
        }

        if (fscanf(racunFile, "%10s", novi->datum) != 1) {
            free(novi);
            fclose(racunFile);
            continue;
        }

        novi->artikli = NULL;
        novi->sljedeci = NULL;

        ucitajArtikle(racunFile, &novi->artikli);

        fclose(racunFile);

        umetniRacun(glava, novi);
    }

    fclose(f);
}

// Upit za artikl u vremenskom razdoblju
void upit(Racun* glava) {

    char naziv[50];
    char pocetniDatum[11];
    char zavrsniDatum[11];

    int ukupnaKolicina = 0;
    float ukupnaPotrosnja = 0;

    printf("Naziv artikla: ");
    scanf(" %49[^\n]", naziv);

    printf("Pocetni datum (YYYY-MM-DD): ");
    scanf("%10s", pocetniDatum);

    printf("Zavrsni datum (YYYY-MM-DD): ");
    scanf("%10s", zavrsniDatum);

    Racun* r = glava;

    while (r != NULL) {

        if (strcmp(r->datum, pocetniDatum) >= 0 &&
            strcmp(r->datum, zavrsniDatum) <= 0) {

            Artikl* a = r->artikli;

            while (a != NULL) {

                int usporedba = strcmp(a->naziv, naziv);

                if (usporedba == 0) {

                    ukupnaKolicina += a->kolicina;

                    ukupnaPotrosnja +=
                        a->kolicina * a->cijena;

                    break;
                }

                if (usporedba > 0)
                    break;

                a = a->sljedeci;
            }
        }

        r = r->sljedeci;
    }

    printf("\nUkupna kolicina: %d\n",
        ukupnaKolicina);

    printf("Ukupna potrosnja: %.2f EUR\n",
        ukupnaPotrosnja);
}

// Oslobadanje memorije
void oslobodiMemoriju(Racun* glava) {

    while (glava != NULL) {

        Racun* r = glava;
        glava = glava->sljedeci;

        Artikl* a = r->artikli;

        while (a != NULL) {

            Artikl* temp = a;
            a = a->sljedeci;

            free(temp);
        }

        free(r);
    }
}

int main() {

    Racun* glava = NULL;

    ucitajRacune(&glava);

    upit(glava);

    oslobodiMemoriju(glava);

    return 0;
}
