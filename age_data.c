#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"
#include "commun.h"

MaillonAge *creer_maillon(unsigned char age)
{
    MaillonAge *nouveau;

    nouveau = malloc(sizeof(MaillonAge));

    if (nouveau == NULL)
    {
        return NULL;
    }

    nouveau->age = age;

    nouveau->total = 0;

    nouveau->conducteurs = 0;
    nouveau->passagers = 0;
    nouveau->pietons = 0;

    nouveau->hommes = 0;
    nouveau->femmes = 0;

    nouveau->conducteurs_hommes = 0;
    nouveau->conducteurs_femmes = 0;

    nouveau->passagers_hommes = 0;
    nouveau->passagers_femmes = 0;

    nouveau->pietons_hommes = 0;
    nouveau->pietons_femmes = 0;

    nouveau->suivant = NULL;
    return nouveau;
}

void maj_compteurs_maillon(MaillonAge *m, int type, int genre) {
    m->total++;

    if (type == 1) {
        m->conducteurs++;
        if (genre == 1) {
            m->hommes++;
            m->conducteurs_hommes++;
        } else if (genre == 2) {
            m->femmes++;
            m->conducteurs_femmes++;
        }
    } else if (type == 2) {
        m->passagers++;
        if (genre == 1) {
            m->hommes++;
            m->passagers_hommes++;
        } else if (genre == 2) {
            m->femmes++;
            m->passagers_femmes++;
        }
    } else if (type == 3) {
        m->pietons++;
        if (genre == 1) {
            m->hommes++;
            m->pietons_hommes++;
        } else if (genre == 2) {
            m->femmes++;
            m->pietons_femmes++;
        }
    } else {
        if (genre == 1) {
            m->hommes++;
        } else if (genre == 2) {
            m->femmes++;
        }
    }
}

MaillonAge *rechercher_age(MaillonAge *tete, unsigned char age) {
    MaillonAge *courant = tete;

    while (courant != NULL) {
        if (courant->age == age) {
            return courant;
        }
        if (courant->age > age) {
            return NULL;
        }
        courant = courant->suivant;
    }

    return NULL;
}

MaillonAge *inserer_age_trie(MaillonAge **tete, unsigned char age) {
    MaillonAge *nouveau = creer_maillon(age);
    if (nouveau == NULL) {
        return NULL;
    }

    if (*tete == NULL || age < (*tete)->age) {
        nouveau->suivant = *tete;
        *tete = nouveau;
        return nouveau;
    }

    MaillonAge *courant = *tete;
    while (courant->suivant != NULL && courant->suivant->age < age) {
        courant = courant->suivant;
    }

    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;

    return nouveau;
}

int inserer_ou_maj_age(MaillonAge **tete, unsigned char age, int type, int genre) {
    if (tete == NULL) {
        return -1;
    }

    MaillonAge *cible = rechercher_age(*tete, age);

    if (cible == NULL) {
        cible = inserer_age_trie(tete, age);
        if (cible == NULL) {
            return -1;
        }
    }

    maj_compteurs_maillon(cible, type, genre);
    return 0;
}

/* type : 0 = tous, 1 = conducteur, 2 = passager, 3 = pieton
   genre : 0 = tous, 1 = homme, 2 = femme */
int valeur_filtree(int type, int genre, MaillonAge *m) {
    if (m == NULL) {
        return 0;
    }
    if (type == 1) {
        if (genre == 1) { return m->conducteurs_hommes; }
        if (genre == 2) { return m->conducteurs_femmes; }
        return m->conducteurs;
    }
    if (type == 2) {
        if (genre == 1) { return m->passagers_hommes; }
        if (genre == 2) { return m->passagers_femmes; }
        return m->passagers;
    }
    if (type == 3) {
        if (genre == 1) { return m->pietons_hommes; }
        if (genre == 2) { return m->pietons_femmes; }
        return m->pietons;
    }
    if (genre == 1) { return m->hommes; }
    if (genre == 2) { return m->femmes; }
    return m->total;
}

long somme_totale_filtree(MaillonAge *tete, int type, int genre) {
    long somme = 0;
    MaillonAge *courant = tete;

    while (courant != NULL) {
        somme = somme + valeur_filtree(type, genre, courant);
        courant = courant->suivant;
    }
    return somme;
}

void afficher_pyramide_age(MaillonAge *tete, int type, int genre) {
    long total = somme_totale_filtree(tete, type, genre);
    MaillonAge *courant = tete;

    if (tete == NULL || total == 0) {
        printf("Aucune donnée pour ce filtre\n");
        return;
    }

    printf("\nPyramide des âges, total filtré : %ld\n\n", total);
    while (courant != NULL) {
        int val = valeur_filtree(type, genre, courant);
        if (val > 0) {
            float pourcentage = ((float)val / total) * 100;
            int taille = (int)(pourcentage * 10);   /* 1 "=" pour 0.1 % */

            if (taille > 60) {
                taille = 60;
            }
            printf("%3d ans : %5.2f%% |", courant->age, pourcentage);
            for (int i = 0; i < taille; i++) {
                printf("=");
            }
            printf("\n");
        }
        courant = courant->suivant;
    }
}

void liberer_ages(MaillonAge *tete) {
    MaillonAge *suivant;

    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void menu_age(MaillonAge *tete) {
    int type = 0, genre = 0;
    int choix, valeur;

    do {
        printf("\n==== CRASH TECH : PYRAMIDE DES ÂGES ====\n");
        printf("Filtres actuels : type = %d, genre = %d (0 = tous)\n", type, genre);
        printf("1. Choisir le type (0 tous, 1 conducteur, 2 passager, 3 piéton)\n");
        printf("2. Choisir le genre (0 tous, 1 homme, 2 femme)\n");
        printf("3. Afficher la pyramide\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = saisir_nombre();

        if (choix == 1) {
            printf("Type : ");
            valeur = saisir_nombre();
            if (valeur >= 0 && valeur <= 3) {
                type = valeur;
            } else {
                printf("Valeur invalide\n");
            }
        } else if (choix == 2) {
            printf("Genre : ");
            valeur = saisir_nombre();
            if (valeur >= 0 && valeur <= 2) {
                genre = valeur;
            } else {
                printf("Valeur invalide\n");
            }
        } else if (choix == 3) {
            afficher_pyramide_age(tete, type, genre);
        } else if (choix != 0) {
            printf("Choix invalide\n");
        }
    } while (choix != 0);
}

void Age_data(char *fichier) {
    MaillonAge *tete = NULL;
    FILE *f = ouvrir_fichier(fichier);
    int annee, id, vehicule, location, user, gravite, genre, naissance, purpose;

    while (fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &id, &vehicule,
                  &location, &user, &gravite, &genre, &naissance, &purpose) == 9) {
        int age = annee - naissance;
        if (naissance > 0 && age >= 0 && age <= 120) {
            if (inserer_ou_maj_age(&tete, age, user, genre) == -1) {
                printf("Erreur : mémoire insuffisante\n");
                exit(1);
            }
        }
    }
    fclose(f);

    menu_age(tete);
    liberer_ages(tete);
}
