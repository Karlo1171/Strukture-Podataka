#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 64
#define MAX_LINE 256

typedef struct Racun* PositionR;
typedef struct Artikl* PositionA;

typedef struct Artikl {
    char naziv[MAX_NAME];
    int kolicina;
    float cijena;
    PositionA next;
} Artikl;

typedef struct Datum {
    int godina;
    int mjesec;
    int dan;
} Datum;

typedef struct Racun {
    Datum datum;
    Artikl headArtikla;
    PositionR next;
} Racun;

PositionA createArtikl(char* naziv, int kolicina, float cijena);
PositionR createRacun(Datum datum);
int compareDate(Datum d1, Datum d2);
int insertSortedArtikl(PositionA head, PositionA novi);
int insertSortedRacun(PositionR head, PositionR novi);
int readRacun(char* imeDatoteke, PositionR headRacuna);
int readRacuni(char* imeDatoteke, PositionR headRacuna);
void printRacuni(PositionR headRacuna);
void upitArtikl(PositionR headRacuna);
void freeArtikli(PositionA head);
void freeRacuni(PositionR headRacuna);

int main(void)
{
    Racun headRacuna = { 0 };
    char odgovor = 'n';

    if (readRacuni("racuni.txt", &headRacuna) != 0) {
        freeRacuni(&headRacuna);
        return -1;
    }

    printRacuni(&headRacuna);

    do {
        upitArtikl(&headRacuna);
        printf("\nZelite li novi upit? (d/n): ");
        scanf(" %c", &odgovor);
    } while (odgovor == 'd' || odgovor == 'D');

    freeRacuni(&headRacuna);
    return 0;
}

PositionA createArtikl(char* naziv, int kolicina, float cijena)
{
    PositionA novi = (PositionA)malloc(sizeof(Artikl));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije za artikl!\n");
        return NULL;
    }

    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->next = NULL;

    return novi;
}

PositionR createRacun(Datum datum)
{
    PositionR novi = (PositionR)malloc(sizeof(Racun));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije za racun!\n");
        return NULL;
    }

    novi->datum = datum;
    novi->headArtikla.next = NULL;
    novi->next = NULL;

    return novi;
}

int compareDate(Datum d1, Datum d2)
{
    if (d1.godina != d2.godina)
        return d1.godina - d2.godina;
    if (d1.mjesec != d2.mjesec)
        return d1.mjesec - d2.mjesec;
    return d1.dan - d2.dan;
}

int insertSortedArtikl(PositionA head, PositionA novi)
{
    PositionA q = head;

    while (q->next != NULL && strcmp(q->next->naziv, novi->naziv) < 0) {
        q = q->next;
    }

    novi->next = q->next;
    q->next = novi;
    return 0;
}

int insertSortedRacun(PositionR head, PositionR novi)
{
    PositionR q = head;

    while (q->next != NULL && compareDate(q->next->datum, novi->datum) < 0) {
        q = q->next;
    }

    novi->next = q->next;
    q->next = novi;
    return 0;
}

int readRacun(char* imeDatoteke, PositionR headRacuna)
{
    FILE* fp = fopen(imeDatoteke, "r");
    char buffer[MAX_LINE] = { 0 };
    Datum d = { 0 };
    PositionR noviRacun = NULL;
    PositionA noviArtikl = NULL;
    char naziv[MAX_NAME] = { 0 };
    int kolicina = 0;
    float cijena = 0.0f;

    if (fp == NULL) {
        printf("Greska pri otvaranju datoteke %s!\n", imeDatoteke);
        return -1;
    }

    if (fgets(buffer, sizeof(buffer), fp) == NULL ||
        sscanf(buffer, "%d-%d-%d", &d.godina, &d.mjesec, &d.dan) != 3) {
        printf("Greska pri citanju datuma iz datoteke %s!\n", imeDatoteke);
        fclose(fp);
        return -1;
    }

    noviRacun = createRacun(d);
    if (noviRacun == NULL) {
        fclose(fp);
        return -1;
    }

    insertSortedRacun(headRacuna, noviRacun);

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (sscanf(buffer, " %63[^,], %d, %f", naziv, &kolicina, &cijena) == 3) {
            noviArtikl = createArtikl(naziv, kolicina, cijena);
            if (noviArtikl == NULL) {
                fclose(fp);
                return -1;
            }
            insertSortedArtikl(&noviRacun->headArtikla, noviArtikl);
        }
    }

    fclose(fp);
    return 0;
}

int readRacuni(char* imeDatoteke, PositionR headRacuna)
{
    FILE* fp = fopen(imeDatoteke, "r");
    char buffer[MAX_LINE] = { 0 };
    char imeRacuna[MAX_LINE] = { 0 };

    if (fp == NULL) {
        printf("Greska pri otvaranju datoteke %s!\n", imeDatoteke);
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (sscanf(buffer, " %255s", imeRacuna) == 1) {
            if (readRacun(imeRacuna, headRacuna) != 0) {
                fclose(fp);
                return -1;
            }
        }
    }

    fclose(fp);
    return 0;
}

void printRacuni(PositionR headRacuna)
{
    PositionR r = headRacuna->next;
    PositionA a = NULL;

    printf("=== Ucitani racuni ===\n");
    while (r != NULL) {
        printf("\nDatum: %04d-%02d-%02d\n", r->datum.godina, r->datum.mjesec, r->datum.dan);
        a = r->headArtikla.next;
        while (a != NULL) {
            printf("  - %s, kolicina: %d, cijena: %.2f\n", a->naziv, a->kolicina, a->cijena);
            a = a->next;
        }
        r = r->next;
    }
}

void upitArtikl(PositionR headRacuna)
{
    char trazeniArtikl[MAX_NAME] = { 0 };
    Datum odDatuma = { 0 };
    Datum doDatuma = { 0 };
    PositionR r = headRacuna->next;
    PositionA a = NULL;
    int ukupnaKolicina = 0;
    float ukupnoPotroseno = 0.0f;

    printf("\nUnesite naziv artikla: ");
    scanf(" %63[^\n]", trazeniArtikl);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    if (scanf("%d-%d-%d", &odDatuma.godina, &odDatuma.mjesec, &odDatuma.dan) != 3) {
        printf("Neispravan format datuma!\n");
        return;
    }

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    if (scanf("%d-%d-%d", &doDatuma.godina, &doDatuma.mjesec, &doDatuma.dan) != 3) {
        printf("Neispravan format datuma!\n");
        return;
    }

    while (r != NULL) {
        if (compareDate(r->datum, odDatuma) >= 0 && compareDate(r->datum, doDatuma) <= 0) {
            a = r->headArtikla.next;
            while (a != NULL) {
                int cmp = strcmp(a->naziv, trazeniArtikl);
                if (cmp == 0) {
                    ukupnaKolicina += a->kolicina;
                    ukupnoPotroseno += a->kolicina * a->cijena;
                }
                else if (cmp > 0) {
                    break;
                }
                a = a->next;
            }
        }
        else if (compareDate(r->datum, doDatuma) > 0) {
            break;
        }
        r = r->next;
    }

    printf("\nArtikl '%s' u razdoblju %04d-%02d-%02d do %04d-%02d-%02d:\n",
           trazeniArtikl,
           odDatuma.godina, odDatuma.mjesec, odDatuma.dan,
           doDatuma.godina, doDatuma.mjesec, doDatuma.dan);
    printf("  Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("  Ukupno potroseno: %.2f\n", ukupnoPotroseno);
}

void freeArtikli(PositionA head)
{
    PositionA temp = NULL;

    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }
}

void freeRacuni(PositionR headRacuna)
{
    PositionR temp = NULL;

    while (headRacuna->next != NULL) {
        temp = headRacuna->next;
        headRacuna->next = temp->next;
        freeArtikli(&temp->headArtikla);
        free(temp);
    }
}
