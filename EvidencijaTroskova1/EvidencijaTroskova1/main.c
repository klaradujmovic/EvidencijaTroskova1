#define _CRT_SECURE_NO_WARNINGS
#include "trosak.h"

int main(void)
{
    int izbor = 0;

    do
    {
        prikaziIzbornik();

        printf("Odaberi opciju: ");
        scanf("%d", &izbor);

        while (getchar() != '\n');

        switch ((MenuOpcije)izbor)
        {
        case DODAJ:
            dodajTrosak();
            break;

        case ISPIS:
            ispisiTroskove();
            break;

        case AZURIRAJ:
            azurirajTrosak();
            break;

        case OBRISI:
            obrisiTrosak();
            break;

        case SORTIRAJ:
            sortirajTroskove();
            break;

        case PRETRAZI:
            pretraziTrosak();
            break;

        case IZLAZ:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Neispravan unos!\n");
        }

    } while (izbor != IZLAZ);

    return 0;
}