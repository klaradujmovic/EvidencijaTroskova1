#define _CRT_SECURE_NO_WARNINGS
#include "trosak.h"

int brojPokretanja = 0;
static int globalniBrojac = 0;

void prikaziIzbornik(void)
{
    printf("\n EVIDENCIJA TROSKOVA \n");
    printf("1. Dodaj trosak\n");
    printf("2. Ispisi troskove\n");
    printf("3. Azuriraj trosak\n");
    printf("4. Obrisi trosak\n");
    printf("5. Sortiraj troskove\n");
    printf("6. Pretrazi trosak\n");
    printf("7. Izlaz\n");
}

int ucitajTroskove(Trosak** troskovi)
{
    FILE* fp = fopen(DATOTEKA, "r");

    if (fp == NULL)
    {
        return 0;
    }

    int broj = 0;
    Trosak temp;

    while (fscanf(fp, "%d %49s %f %19s",
        &temp.id,
        temp.naziv,
        &temp.iznos,
        temp.datum) == 4)
    {
        broj++;
    }

    rewind(fp);

    *troskovi = (Trosak*)calloc(broj, sizeof(Trosak));

    if (*troskovi == NULL)
    {
        fclose(fp);
        return 0;
    }

    for (int i = 0; i < broj; i++)
    {
        fscanf(fp, "%d %49s %f %19s",
            &(*troskovi)[i].id,
            (*troskovi)[i].naziv,
            &(*troskovi)[i].iznos,
            (*troskovi)[i].datum);
    }

    fclose(fp);

    return broj;
}

void dodajTrosak(void)
{
    brojPokretanja++;
    globalniBrojac++;

    FILE* fp = fopen(DATOTEKA, "a");

    if (fp == NULL)
    {
        perror("Greska otvaranja datoteke");
        return;
    }

    Trosak novi;

    printf("Unesi ID: ");
    scanf("%d", &novi.id);

    printf("Unesi naziv troska: ");
    scanf("%49s", novi.naziv);

    printf("Unesi iznos: ");
    scanf("%f", &novi.iznos);

    printf("Unesi datum: ");
    scanf("%19s", novi.datum);

    fprintf(fp, "%d %s %.2f %s\n",
        novi.id,
        novi.naziv,
        novi.iznos,
        novi.datum);

    fclose(fp);

    printf("Trosak uspjesno dodan!\n");
    printf("Broj dodavanja tijekom rada programa: %d\n", brojPokretanja);
}

void ispisiTroskove(void)
{
    FILE* fp = fopen(DATOTEKA, "r");

    if (fp == NULL)
    {
        perror("Datoteka ne postoji");
        return;
    }

    Trosak temp;

    printf("\n  POPIS TROSKOVA  \n");

    while (fscanf(fp, "%d %49s %f %19s",
        &temp.id,
        temp.naziv,
        &temp.iznos,
        temp.datum) == 4)
    {
        printf("ID: %d\n", temp.id);
        printf("Naziv: %s\n", temp.naziv);
        printf("Iznos: %.2f\n", temp.iznos);
        printf("Datum: %s\n", temp.datum);
        printf("----------------------\n");
    }

    fclose(fp);
}

void spremiSveTroskove(Trosak* troskovi, int broj)
{
    if (troskovi == NULL || broj <= 0)
    {
        return;
    }

    FILE* fp = fopen(DATOTEKA, "w");

    if (fp == NULL)
    {
        perror("Greska");
        return;
    }

    for (int i = 0; i < broj; i++)
    {
        fprintf(fp, "%d %s %.2f %s\n",
            troskovi[i].id,
            troskovi[i].naziv,
            troskovi[i].iznos,
            troskovi[i].datum);
    }

    fclose(fp);
}

void azurirajTrosak(void)
{
    Trosak* troskovi = NULL;

    int broj = ucitajTroskove(&troskovi);

    if (broj == 0)
    {
        printf("Nema troskova.\n");
        return;
    }

    int id;
    int pronaden = 0;

    printf("Unesi ID troska za azuriranje: ");
    scanf("%d", &id);

    for (int i = 0; i < broj; i++)
    {
        if (troskovi[i].id == id)
        {
            printf("Novi naziv: ");
            scanf("%49s", troskovi[i].naziv);

            printf("Novi iznos: ");
            scanf("%f", &troskovi[i].iznos);

            printf("Novi datum: ");
            scanf("%19s", troskovi[i].datum);

            pronaden = 1;
            break;
        }
    }

    if (pronaden)
    {
        spremiSveTroskove(troskovi, broj);
        printf("Azuriranje uspjesno.\n");
    }
    else
    {
        printf("Trosak nije pronaden.\n");
    }

    free(troskovi);
    troskovi = NULL;
}

void obrisiTrosak(void)
{
    Trosak* troskovi = NULL;

    int broj = ucitajTroskove(&troskovi);

    if (broj == 0)
    {
        printf("Nema troskova.\n");
        return;
    }

    int id;

    printf("Unesi ID za brisanje: ");
    scanf("%d", &id);

    FILE* temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        perror("Greska");
        free(troskovi);
        troskovi = NULL;
        return;
    }

    for (int i = 0; i < broj; i++)
    {
        if (troskovi[i].id != id)
        {
            fprintf(temp, "%d %s %.2f %s\n",
                troskovi[i].id,
                troskovi[i].naziv,
                troskovi[i].iznos,
                troskovi[i].datum);
        }
    }

    fclose(temp);

    remove(DATOTEKA);
    rename("temp.txt", DATOTEKA);

    free(troskovi);
    troskovi = NULL;

    printf("Trosak obrisan.\n");
}

int usporedi(const void* a, const void* b)
{
    const Trosak* t1 = (const Trosak*)a;
    const Trosak* t2 = (const Trosak*)b;

    if (t1->iznos > t2->iznos)
    {
        return 1;
    }

    if (t1->iznos < t2->iznos)
    {
        return -1;
    }

    return 0;
}

int usporediNaziv(const void* a, const void* b)
{
    const Trosak* t1 = (const Trosak*)a;
    const Trosak* t2 = (const Trosak*)b;

    return strcmp(t1->naziv, t2->naziv);
}

int rekurzivnoPretraziNaziv(Trosak* troskovi, int lijevo, int desno, const char* naziv)
{
    if (troskovi == NULL || naziv == NULL)
    {
        return -1;
    }

    if (lijevo > desno)
    {
        return -1;
    }

    int sredina = lijevo + (desno - lijevo) / 2;
    int rezultat = strcmp(troskovi[sredina].naziv, naziv);

    if (rezultat == 0)
    {
        return sredina;
    }

    if (rezultat > 0)
    {
        return rekurzivnoPretraziNaziv(troskovi, lijevo, sredina - 1, naziv);
    }

    return rekurzivnoPretraziNaziv(troskovi, sredina + 1, desno, naziv);
}

void sortirajTroskove(void)
{
    Trosak* troskovi = NULL;

    int broj = ucitajTroskove(&troskovi);

    if (broj == 0)
    {
        printf("Nema troskova.\n");
        return;
    }

    qsort(troskovi, broj, sizeof(Trosak), usporedi);

    printf("\n  SORTIRANI TROSKOVI  \n");

    for (int i = 0; i < broj; i++)
    {
        printf("%d %s %.2f %s\n",
            troskovi[i].id,
            troskovi[i].naziv,
            troskovi[i].iznos,
            troskovi[i].datum);
    }

    free(troskovi);
    troskovi = NULL;
}

void pretraziTrosak(void)
{
    Trosak* troskovi = NULL;

    int broj = ucitajTroskove(&troskovi);

    if (broj == 0)
    {
        printf("Nema troskova.\n");
        return;
    }

    char naziv[MAX_NAZIV];

    printf("Unesi naziv troska: ");
    scanf("%49s", naziv);

    qsort(troskovi, broj, sizeof(Trosak), usporediNaziv);

    int indeks = rekurzivnoPretraziNaziv(troskovi, 0, broj - 1, naziv);

    if (indeks != -1)
    {
        printf("\nPronaden trosak:\n");
        printf("ID: %d\n", troskovi[indeks].id);
        printf("Naziv: %s\n", troskovi[indeks].naziv);
        printf("Iznos: %.2f\n", troskovi[indeks].iznos);
        printf("Datum: %s\n", troskovi[indeks].datum);
    }
    else
    {
        printf("Trosak nije pronaden.\n");
    }

    free(troskovi);
    troskovi = NULL;
}