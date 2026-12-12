#include <stdio.h>
#include <stdlib.h>
#include "commun.h"

/* ouvre le fichier et saute la 1ere ligne (les noms des colonnes) */
FILE *ouvrir_fichier(char *nom) {
    FILE *f = fopen(nom, "r");
    char ligne[1000];

    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom);
        exit(1);
    }
    if (fgets(ligne, 1000, f) == NULL) {
        printf("Erreur : le fichier %s est vide\n", nom);
        exit(1);
    }
    return f;
}

/* lit un nombre au clavier : -1 si ce n'est pas un nombre, 0 si fin de saisie */
int saisir_nombre(void) {
    char saisie[64];

    if (fgets(saisie, 64, stdin) == NULL) {
        return 0;
    }
    if (saisie[0] < '0' || saisie[0] > '9') {
        return -1;
    }
    return atoi(saisie);
}