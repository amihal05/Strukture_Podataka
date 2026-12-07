#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct direktorij {
    char naziv[50];
    struct direktorij* prvi;
    struct direktorij* sljedeci;
    struct direktorij* roditelj;
} DIREKTORIJ;

// Kreiranje novog direktorija
DIREKTORIJ* kreiraj(char* naziv, DIREKTORIJ* roditelj)
{
    DIREKTORIJ* novi;

    novi = (DIREKTORIJ*)malloc(sizeof(DIREKTORIJ));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }

    strcpy(novi->naziv, naziv);

    novi->prvi = NULL;
    novi->sljedeci = NULL;
    novi->roditelj = roditelj;

    return novi;
}

// Dodavanje novog pod-direktorija
int dodaj(DIREKTORIJ* trenutni, char* naziv)
{
    DIREKTORIJ* novi, * temp;

    temp = trenutni->prvi;

    // Provjera postoji li direktorij istog naziva
    while (temp != NULL) {
        if (strcmp(temp->naziv, naziv) == 0) {
            printf("Direktorij vec postoji!\n");
            return 0;
        }

        temp = temp->sljedeci;
    }

    novi = kreiraj(naziv, trenutni);

    if (novi == NULL)
        return 0;

    // Dodavanje na pocetak liste
    novi->sljedeci = trenutni->prvi;
    trenutni->prvi = novi;

    printf("Direktorij je uspjesno kreiran.\n");

    return 1;
}

// Ulazak u pod-direktorij (cd dir)
int cd(DIREKTORIJ** trenutni, char* naziv)
{
    DIREKTORIJ* temp;

    temp = (*trenutni)->prvi;

    while (temp != NULL) {
        if (strcmp(temp->naziv, naziv) == 0) {
            *trenutni = temp;
            return 1;
        }

        temp = temp->sljedeci;
    }

    printf("Direktorij ne postoji!\n");

    return 0;
}

// Povratak u roditeljski direktorij (cd..)
int cd_nazad(DIREKTORIJ** trenutni)
{
    if ((*trenutni)->roditelj == NULL) {
        printf("Vec se nalazite u glavnom direktoriju!\n");
        return 0;
    }

    *trenutni = (*trenutni)->roditelj;

    return 1;
}

// Ispis sadrzaja direktorija (dir)
void dir(DIREKTORIJ* trenutni)
{
    DIREKTORIJ* temp;

    printf("\nSadrzaj direktorija %s:\n",
        trenutni->naziv);

    temp = trenutni->prvi;

    if (temp == NULL) {
        printf("Direktorij je prazan.\n");
        return;
    }

    while (temp != NULL) {
        printf("<DIR>  %s\n", temp->naziv);
        temp = temp->sljedeci;
    }
}

// Oslobadanje memorije cijelog stabla
void oslobodi(DIREKTORIJ* korijen)
{
    DIREKTORIJ* temp, * sljedeci;

    temp = korijen->prvi;

    while (temp != NULL) {
        sljedeci = temp->sljedeci;

        oslobodi(temp);
        free(temp);

        temp = sljedeci;
    }

    korijen->prvi = NULL;
}

int main()
{
    DIREKTORIJ* korijen, * trenutni;

    char naziv[50];
    int izbor;

    // Kreiranje glavnog direktorija
    korijen = kreiraj("C:", NULL);

    if (korijen == NULL)
        return 1;

    trenutni = korijen;

    do {
        printf("\n--------------------------------\n");
        printf("Trenutni direktorij: %s\n",
            trenutni->naziv);
        printf("--------------------------------\n");

        printf("1 - md (novi direktorij)\n");
        printf("2 - cd dir (ulazak u direktorij)\n");
        printf("3 - cd.. (povratak)\n");
        printf("4 - dir (ispis direktorija)\n");
        printf("5 - izlaz\n");

        printf("\nOdaberite naredbu: ");

        if (scanf("%d", &izbor) != 1) {
            printf("Neispravan unos!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (izbor) {

        case 1:
            printf("Unesite naziv novog direktorija: ");
            scanf("%49s", naziv);

            dodaj(trenutni, naziv);
            break;

        case 2:
            printf("Unesite naziv direktorija: ");
            scanf("%49s", naziv);

            cd(&trenutni, naziv);
            break;

        case 3:
            cd_nazad(&trenutni);
            break;

        case 4:
            dir(trenutni);
            break;

        case 5:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Nepostojeca naredba!\n");
        }

    } while (izbor != 5);

    // Oslobadanje memorije
    oslobodi(korijen);
    free(korijen);

    return 0;
}
