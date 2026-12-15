#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Cvor {
    double podatak;
    struct Cvor* sljedeci;
} Cvor;

void push(Cvor** vrh, double broj) {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        exit(1);
    }

    novi->podatak = broj;
    novi->sljedeci = *vrh;
    *vrh = novi;
}

double pop(Cvor** vrh) {
    if (*vrh == NULL) {
        printf("Stog je prazan!\n");
        exit(1);
    }

    Cvor* pomocni = *vrh;
    double broj = pomocni->podatak;

    *vrh = (*vrh)->sljedeci;
    free(pomocni);

    return broj;
}

int prazan(Cvor* vrh) {
    return vrh == NULL;
}

double izracunajPostfix(char izraz[]) {
    Cvor* vrh = NULL;
    char* token = strtok(izraz, " \t\n");

    while (token != NULL) {
        if (strcmp(token, "+") == 0 ||
            strcmp(token, "-") == 0 ||
            strcmp(token, "*") == 0 ||
            strcmp(token, "/") == 0) {

            double desni = pop(&vrh);
            double lijevi = pop(&vrh);
            double rezultat;

            if (strcmp(token, "+") == 0)
                rezultat = lijevi + desni;

            else if (strcmp(token, "-") == 0)
                rezultat = lijevi - desni;

            else if (strcmp(token, "*") == 0)
                rezultat = lijevi * desni;

            else {
                if (desni == 0) {
                    printf("Dijeljenje s nulom!\n");
                    exit(1);
                }

                rezultat = lijevi / desni;
            }

            push(&vrh, rezultat);
        }
        else {
            push(&vrh, atof(token));
        }

        token = strtok(NULL, " \t\n");
    }

    if (vrh == NULL || vrh->sljedeci != NULL) {
        printf("Neispravan postfix izraz!\n");
        exit(1);
    }

    double rezultat = pop(&vrh);

    return rezultat;
}

int main() {
    FILE* datoteka;
    char izraz[256];

    datoteka = fopen("postfix.txt", "r");

    if (datoteka == NULL) {
        printf("Greska pri otvaranju datoteke!\n");
        return 1;
    }

    if (fgets(izraz, sizeof(izraz), datoteka) == NULL) {
        printf("Datoteka je prazna!\n");
        fclose(datoteka);
        return 1;
    }

    fclose(datoteka);

    double rezultat = izracunajPostfix(izraz);

    printf("Rezultat postfix izraza je: %.2f\n", rezultat);

    return 0;
}
