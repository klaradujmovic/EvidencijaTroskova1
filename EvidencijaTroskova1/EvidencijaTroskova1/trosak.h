#define _CRT_SECURE_NO_WARNINGS
#ifndef TROSAK_H
#define TROSAK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define DATOTEKA "troskovi.txt"
#define MAX_NAZIV 50
#define MAX_DATUM 20

extern int brojPokretanja;

typedef enum
{
    DODAJ = 1,
    ISPIS,
    AZURIRAJ,
    OBRISI,
    SORTIRAJ,
    PRETRAZI,
    IZLAZ
} MenuOpcije;

typedef struct
{
    int id;
    char naziv[MAX_NAZIV];
    float iznos;
    char datum[MAX_DATUM];
} Trosak;

void prikaziIzbornik(void);

void dodajTrosak(void);
void ispisiTroskove(void);
void azurirajTrosak(void);
void obrisiTrosak(void);

void sortirajTroskove(void);
void pretraziTrosak(void);

int ucitajTroskove(Trosak** troskovi);
void spremiSveTroskove(Trosak* troskovi, int broj);

#endif