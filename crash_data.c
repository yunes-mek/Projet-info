#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"
#include "commun.h"

int hauteur(Accident *a) {
    if (a == NULL) {
        return 0;
    }
    return a->hauteur;
}

void maj_hauteur(Accident *a) {
    int g = hauteur(a->gauche);
    int d = hauteur(a->droite);

    if (g > d) {
        a->hauteur = g + 1;
    } else {
        a->hauteur = d + 1;
    }
}

Accident *rotation_droite(Accident *y) {
    Accident *x = y->gauche;

    y->gauche = x->droite;
    x->droite = y;
    maj_hauteur(y);
    maj_hauteur(x);
    return x;
}

Accident *rotation_gauche(Accident *x) {
    Accident *y = x->droite;

    x->droite = y->gauche;
    y->gauche = x;
    maj_hauteur(x);
    maj_hauteur(y);
    return y;
}

Accident *creer_accident(long long cle) {
    Accident *nouveau = malloc(sizeof(Accident));

    if (nouveau == NULL) {
        return NULL;
    }
    nouveau->cle = cle;
    nouveau->hauteur = 1;
    nouveau->vehicules = NULL;
    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    return nouveau;
}

/* ajoute le noeud "nouveau" dans l'arbre puis reequilibre */
Accident *inserer_accident(Accident *racine, Accident *nouveau) {
    if (racine == NULL) {
        return nouveau;
    }
    if (nouveau->cle < racine->cle) {
        racine->gauche = inserer_accident(racine->gauche, nouveau);
    } else {
        racine->droite = inserer_accident(racine->droite, nouveau);
    }

    maj_hauteur(racine);
    int equilibre = hauteur(racine->gauche) - hauteur(racine->droite);

    if (equilibre > 1) {
        if (hauteur(racine->gauche->gauche) < hauteur(racine->gauche->droite)) {
            racine->gauche = rotation_gauche(racine->gauche);
        }
        return rotation_droite(racine);
    }
    if (equilibre < -1) {
        if (hauteur(racine->droite->droite) < hauteur(racine->droite->gauche)) {
            racine->droite = rotation_droite(racine->droite);
        }
        return rotation_gauche(racine);
    }
    return racine;
}

Accident *rechercher_accident(Accident *racine, long long cle) {
    while (racine != NULL) {
        if (cle == racine->cle) {
            return racine;
        }
        if (cle < racine->cle) {
            racine = racine->gauche;
        } else {
            racine = racine->droite;
        }
    }
    return NULL;
}

/* ajoute une victime dans son vehicule (le vehicule est cree s'il n'existe pas) */
void ajouter_victime(Accident *acc, int annee, int naissance, int id_vehicule,
                     int purpose, int type, int genre, int gravite) {
    Vehicule *v = acc->vehicules;
    Vehicule *dernier = NULL;
    Victime *nouvelle;
    int age = annee - naissance;

    while (v != NULL && v->id != id_vehicule) {
        dernier = v;
        v = v->suivant;
    }
    if (v == NULL) {
        v = malloc(sizeof(Vehicule));
        if (v == NULL) {
            printf("Erreur : mémoire insuffisante\n");
            exit(1);
        }
        v->id = id_vehicule;
        v->purpose = purpose;
        v->victimes = NULL;
        v->suivant = NULL;
        if (dernier == NULL) {
            acc->vehicules = v;
        } else {
            dernier->suivant = v;
        }
    }

    nouvelle = malloc(sizeof(Victime));
    if (nouvelle == NULL) {
        printf("Erreur : mémoire insuffisante\n");
        exit(1);
    }
    if (naissance > 0 && age >= 0 && age <= 120) {
        nouvelle->age = age;
    } else {
        nouvelle->age = 255;
    }
    nouvelle->type = type;
    nouvelle->genre = genre;
    nouvelle->gravite = gravite;
    nouvelle->suivant = v->victimes;
    v->victimes = nouvelle;
}

void afficher_accident(Accident *acc) {
    Vehicule *v = acc->vehicules;
    Victime *p;

    printf("\nAccident %lld/%08lld\n", acc->cle / FACTEUR, acc->cle % FACTEUR);
    while (v != NULL) {
        printf("\n Véhicule %d - trajet : ", v->id);
        if (v->purpose == 1) {
            printf("Domicile - travail\n");
        } else if (v->purpose == 2) {
            printf("Domicile - école\n");
        } else if (v->purpose == 3) {
            printf("Courses\n");
        } else if (v->purpose == 4) {
            printf("Déplacement professionnel\n");
        } else if (v->purpose == 5) {
            printf("Loisirs\n");
        } else if (v->purpose >= 6) {
            printf("Autre\n");
        } else {
            printf("Non renseigné\n");
        }

        p = v->victimes;
        while (p != NULL) {
            if (p->age == 255) {
                printf("   - âge inconnu");
            } else {
                printf("   - %d ans", p->age);
            }
            if (p->genre == 1) {
                printf(", masculin");
            } else if (p->genre == 2) {
                printf(", féminin");
            } else {
                printf(", genre non renseigné");
            }
            if (p->type == 1) {
                printf(", conducteur");
            } else if (p->type == 2) {
                printf(", passager");
            } else if (p->type == 3) {
                printf(", piéton");
            }
            if (p->gravite == 1) {
                printf(", indemne\n");
            } else if (p->gravite == 2) {
                printf(", tué\n");
            } else if (p->gravite == 3) {
                printf(", blessé grave\n");
            } else if (p->gravite == 4) {
                printf(", blessé léger\n");
            } else {
                printf(", gravité inconnue\n");
            }
            p = p->suivant;
        }
        v = v->suivant;
    }
}

void liberer_accidents(Accident *racine) {
    Vehicule *v;
    Vehicule *vsuivant;
    Victime *p;
    Victime *psuivant;

    if (racine == NULL) {
        return;
    }
    liberer_accidents(racine->gauche);
    liberer_accidents(racine->droite);

    v = racine->vehicules;
    while (v != NULL) {
        vsuivant = v->suivant;
        p = v->victimes;
        while (p != NULL) {
            psuivant = p->suivant;
            free(p);
            p = psuivant;
        }
        free(v);
        v = vsuivant;
    }
    free(racine);
}

void menu_crash(Accident *racine) {
    int choix, annee, id;
    Accident *acc;

    do {
        printf("\n==== CRASH TECH : RECHERCHE D'ACCIDENT ====\n");
        printf("1. Rechercher un accident\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = saisir_nombre();

        if (choix == 1) {
            printf("Année : ");
            annee = saisir_nombre();
            printf("Identifiant de l'accident : ");
            id = saisir_nombre();
            if (annee < 0 || id < 0 || id >= FACTEUR) {
                printf("Saisie invalide\n");
            } else {
                acc = rechercher_accident(racine, annee * FACTEUR + id);
                if (acc == NULL) {
                    printf("Aucun accident ne correspond à cette recherche\n");
                } else {
                    afficher_accident(acc);
                }
            }
        } else if (choix != 0) {
            printf("Choix invalide\n");
        }
    } while (choix != 0);
}

void Crash_data(char *fichier) {
    Accident *racine = NULL;
    Accident *dernier = NULL;   /* dernier accident lu, evite de le rechercher a chaque ligne */
    FILE *f = ouvrir_fichier(fichier);
    int annee, id, vehicule, location, user, gravite, genre, naissance, purpose;
    long long cle;

    while (fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &id, &vehicule,
                  &location, &user, &gravite, &genre, &naissance, &purpose) == 9) {
        if (id < 0 || id >= FACTEUR) {
            printf("Erreur : identifiant d'accident invalide\n");
            exit(1);
        }
        cle = annee * FACTEUR + id;
        if (dernier == NULL || dernier->cle != cle) {
            dernier = rechercher_accident(racine, cle);
            if (dernier == NULL) {
                dernier = creer_accident(cle);
                if (dernier == NULL) {
                    printf("Erreur : mémoire insuffisante\n");
                    exit(1);
                }
                racine = inserer_accident(racine, dernier);
            }
        }
        ajouter_victime(dernier, annee, naissance, vehicule, purpose, user, genre, gravite);
    }
    fclose(f);

    menu_crash(racine);
    liberer_accidents(racine);
}
