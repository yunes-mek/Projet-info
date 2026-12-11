#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ================= STRUCTURES ================= */

typedef struct {
    long accident;
    long mort;
    long indemne;
    long grave;
    long leger;
} Stats;

typedef struct MaillonAge {
    unsigned char age;

    unsigned int total;

    unsigned int conducteurs;
    unsigned int passagers;
    unsigned int pietons;

    unsigned int hommes;
    unsigned int femmes;

    unsigned int conducteurs_hommes;
    unsigned int conducteurs_femmes;
    unsigned int passagers_hommes;
    unsigned int passagers_femmes;
    unsigned int pietons_hommes;
    unsigned int pietons_femmes;

    struct MaillonAge *suivant;
} MaillonAge;

/* Victime d'un véhicule */
typedef struct Victime {
    unsigned char age;     
    unsigned char type;     
    unsigned char genre;    
    unsigned char gravite;   
    struct Victime *suivant;
} Victime;

/* Véhicule d'un accident */
typedef struct Vehicule {
    char id[16];
    signed char purpose;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

/* Noeud de l'AVL = un accident */
typedef struct Accident {
    long long cle;           
    signed char hauteur;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;

/* ================= LECTURE DU FICHIER ================= */

/* Ouvre le fichier, arrête le programme si impossible.
   Saute la 1ère ligne si c'est un entête (ne commence pas par un chiffre) */
FILE *ouvrir_fichier(char *nom) {
    FILE *f = fopen(nom, "r");
    char ligne[1000];

    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom);
        exit(1);
    }
    if (fgets(ligne, 1000, f) != NULL) {
        if (ligne[0] >= '0' && ligne[0] <= '9') {
            rewind(f);     
        }
    }
    return f;
}

/* Après la lecture : si on n'est pas à la fin du fichier, une ligne est invalide */
void verifier_fin(FILE *f) {
    if (!feof(f)) {
        printf("Erreur : ligne invalide dans le fichier\n");
        exit(1);
    }
}

/* Lit un nombre au clavier. -1 si invalide, -2 si fin de saisie */
long saisir_nombre(void) {
    char saisie[64];
    char *fin;
    long n;

    if (fgets(saisie, 64, stdin) == NULL) {
        return -2;
    }
    n = strtol(saisie, &fin, 10);
    if (fin == saisie || n < 0) {
        return -1;
    }
    return n;
}

/* ================= YEAR_DATA ================= */

void initialiserTab(Stats tab[]) {
    for (int i = 0; i < 20; i++) {
        tab[i].accident = 0;
        tab[i].mort = 0;
        tab[i].indemne = 0;
        tab[i].grave = 0;
        tab[i].leger = 0;
    }
}

void lire_fichier(Stats tab[], char *fichier) {
    FILE *data = ouvrir_fichier(fichier);
    char vehicule[16];
    long id;
    int annee, location, user, gravite, genre, naissance, purpose;
    int derniere_annee = 0;
    long dernier_id = -1;

    while (fscanf(data, "%d;%ld;%15[^;];%d;%d;%d;%d;%d;%d",
                  &annee, &id, vehicule, &location, &user, &gravite, &genre, &naissance, &purpose) == 9) {
        int i = annee - 2005;
        if (i >= 0 && i < 20) {
            /* nouvel accident si l'année ou l'id change */
            if (annee != derniere_annee || id != dernier_id) {
                tab[i].accident++;
                derniere_annee = annee;
                dernier_id = id;
            }
            if (gravite == 1) {
                tab[i].indemne++;
            } else if (gravite == 2) {
                tab[i].mort++;
            } else if (gravite == 3) {
                tab[i].grave++;
            } else if (gravite == 4) {
                tab[i].leger++;
            }
        }
    }
    verifier_fin(data);
    fclose(data);
}

void afficher_stats(Stats tab[], int annee) {
    int i = annee - 2005;

    printf("\nStatistiques de %d\n", annee);
    printf("Nombre d'accidents : %ld\n", tab[i].accident);
    printf("Nombre de morts : %ld\n", tab[i].mort);
    printf("Nombre d'indemnes : %ld\n", tab[i].indemne);
    printf("Nombre de blessés graves : %ld\n", tab[i].grave);
    printf("Nombre de blessés légers : %ld\n", tab[i].leger);
}

void menu(Stats tab[]) {
    long choix, annee;

    do {
        printf("\n==== CRASH TECH ====\n");
        printf("1. Consulter une année\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = saisir_nombre();

        if (choix == 1) {
            printf("Entrez une année (2005-2024) : ");
            annee = saisir_nombre();
            if (annee >= 2005 && annee <= 2024) {
                afficher_stats(tab, (int)annee);
            } else {
                printf("Année invalide\n");
            }
        } else if (choix != 0 && choix != -2) {
            printf("Choix invalide\n");
        }
    } while (choix != 0 && choix != -2);
}

void Year_data(char *fichier) {
    Stats tab[20];

    initialiserTab(tab);
    lire_fichier(tab, fichier);
    menu(tab);
}

/* ================= AGE_DATA ================= */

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

/* type : 0 = tous, 1 = conducteur, 2 = passager, 3 = piéton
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
    long max = 0;
    MaillonAge *courant = tete;

    if (tete == NULL || total == 0) {
        printf("Aucune donnée pour ce filtre\n");
        return;
    }

    /* plus grande valeur, pour que les barres tiennent sur l'écran */
    while (courant != NULL) {
        int val = valeur_filtree(type, genre, courant);
        if (val > max) {
            max = val;
        }
        courant = courant->suivant;
    }

    printf("\nPyramide des âges, total filtré : %ld\n\n", total);
    courant = tete;
    while (courant != NULL) {
        int val = valeur_filtree(type, genre, courant);
        if (val > 0) {
            float pourcentage = ((float)val / total) * 100;
            int taille = (int)((long)val * 40 / max);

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
    long choix, valeur;
    char *noms_type[4] = {"tous", "conducteurs", "passagers", "piétons"};
    char *noms_genre[3] = {"tous", "hommes", "femmes"};

    do {
        printf("\n==== CRASH TECH : PYRAMIDE DES ÂGES ====\n");
        printf("Filtres actuels : type = %s, genre = %s\n", noms_type[type], noms_genre[genre]);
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
                type = (int)valeur;
            } else {
                printf("Valeur invalide\n");
            }
        } else if (choix == 2) {
            printf("Genre : ");
            valeur = saisir_nombre();
            if (valeur >= 0 && valeur <= 2) {
                genre = (int)valeur;
            } else {
                printf("Valeur invalide\n");
            }
        } else if (choix == 3) {
            afficher_pyramide_age(tete, type, genre);
        } else if (choix != 0 && choix != -2) {
            printf("Choix invalide\n");
        }
    } while (choix != 0 && choix != -2);
}

void Age_data(char *fichier) {
    MaillonAge *tete = NULL;
    FILE *f = ouvrir_fichier(fichier);
    char vehicule[16];
    long id;
    int annee, location, user, gravite, genre, naissance, purpose;

    while (fscanf(f, "%d;%ld;%15[^;];%d;%d;%d;%d;%d;%d",
                  &annee, &id, vehicule, &location, &user, &gravite, &genre, &naissance, &purpose) == 9) {
        int age = annee - naissance;
        if (naissance > 0 && age >= 0 && age <= 120) {
            if (inserer_ou_maj_age(&tete, (unsigned char)age, user, genre) == -1) {
                printf("Erreur : mémoire insuffisante\n");
                exit(1);
            }
        }
    }
    verifier_fin(f);
    fclose(f);

    menu_age(tete);
    liberer_ages(tete);
}

/* ================= CRASH_DATA ================= */

#define FACTEUR 10000000000

/* ---------- AVL ---------- */

static int hauteur(Accident *a) {
    if (a == NULL) {
        return 0;
    }
    return a->hauteur;
}

static void maj_hauteur(Accident *a) {
    int g = hauteur(a->gauche);
    int d = hauteur(a->droite);

    if (g > d) {
        a->hauteur = g + 1;
    } else {
        a->hauteur = d + 1;
    }
}

static Accident *rotation_droite(Accident *y) {
    Accident *x = y->gauche;

    y->gauche = x->droite;
    x->droite = y;
    maj_hauteur(y);
    maj_hauteur(x);
    return x;
}

static Accident *rotation_gauche(Accident *x) {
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

/* Insère le noeud "nouveau" (de clé absente de l'arbre) et rééquilibre */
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

/* ---------- Véhicules et victimes ---------- */

void ajouter_victime(Accident *acc, int annee, int naissance, char *id_vehicule,
                     int purpose, int type, int genre, int gravite) {
    Vehicule *v = acc->vehicules;
    Vehicule *dernier = NULL;

    /* on cherche le véhicule dans la liste */
    while (v != NULL && strcmp(v->id, id_vehicule) != 0) {
        dernier = v;
        v = v->suivant;
    }
    if (v == NULL) {
        v = malloc(sizeof(Vehicule));
        if (v == NULL) {
            printf("Erreur : mémoire insuffisante\n");
            exit(1);
        }
        strcpy(v->id, id_vehicule);
        v->purpose = (signed char)purpose;
        v->victimes = NULL;
        v->suivant = NULL;
        if (dernier == NULL) {
            acc->vehicules = v;
        } else {
            dernier->suivant = v;
        }
    }

    Victime *nouvelle = malloc(sizeof(Victime));
    if (nouvelle == NULL) {
        printf("Erreur : mémoire insuffisante\n");
        exit(1);
    }
    int age = annee - naissance;
    if (naissance > 0 && age >= 0 && age <= 120) {
        nouvelle->age = (unsigned char)age;
    } else {
        nouvelle->age = 255;
    }
    nouvelle->type = (type >= 1 && type <= 3) ? (unsigned char)type : 0;
    nouvelle->genre = (genre == 1 || genre == 2) ? (unsigned char)genre : 0;
    nouvelle->gravite = (gravite >= 1 && gravite <= 4) ? (unsigned char)gravite : 0;
    nouvelle->suivant = v->victimes;
    v->victimes = nouvelle;
}

/* ---------- Affichage ---------- */

char *texte_trajet(int p) {
    if (p == 1) { return "Domicile - travail"; }
    if (p == 2) { return "Domicile - école"; }
    if (p == 3) { return "Courses"; }
    if (p == 4) { return "Déplacement professionnel"; }
    if (p == 5) { return "Loisirs"; }
    if (p >= 6) { return "Autre"; }
    return "Non renseigné";
}

char *texte_gravite(int g) {
    if (g == 1) { return "indemne"; }
    if (g == 2) { return "tué"; }
    if (g == 3) { return "blessé grave"; }
    if (g == 4) { return "blessé léger"; }
    return "inconnue";
}

char *texte_type(int t) {
    if (t == 1) { return "conducteur"; }
    if (t == 2) { return "passager"; }
    if (t == 3) { return "piéton"; }
    return "inconnu";
}

#char *texte_genre(int g) {
    if (g == 1) { return "masculin"; }
    if (g == 2) { return "féminin"; }
    return "non renseigné";
}

void afficher_accident(Accident *acc) {
    Vehicule *v = acc->vehicules;

    printf("\nAccident %lld/%010lld\n", acc->cle / FACTEUR, acc->cle % FACTEUR);
    while (v != NULL) {
        printf("\n Véhicule %s - trajet : %s\n", v->id, texte_trajet(v->purpose));
        Victime *p = v->victimes;
        while (p != NULL) {
            if (p->age == 255) {
                printf("   - âge inconnu");
            } else {
                printf("   - %d ans", p->age);
            }
            printf(", %s, %s, %s\n", texte_genre(p->genre), texte_type(p->type),
                   texte_gravite(p->gravite));
            p = p->suivant;
        }
        v = v->suivant;
    }
}

/* ---------- Libération ---------- */

void liberer_accidents(Accident *racine) {
    if (racine == NULL) {
        return;
    }
    liberer_accidents(racine->gauche);
    liberer_accidents(racine->droite);

    Vehicule *v = racine->vehicules;
    while (v != NULL) {
        Vehicule *vsuivant = v->suivant;
        Victime *p = v->victimes;
        while (p != NULL) {
            Victime *psuivant = p->suivant;
            free(p);
            p = psuivant;
        }
        free(v);
        v = vsuivant;
    }
    free(racine);
}

/* ---------- Menu et programme ---------- */

void menu_crash(Accident *racine) {
    long choix, annee, id;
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
        } else if (choix != 0 && choix != -2) {
            printf("Choix invalide\n");
        }
    } while (choix != 0 && choix != -2);
}

void Crash_data(char *fichier) {
    Accident *racine = NULL;
    Accident *dernier = NULL;   /* dernier accident lu : évite de chercher à chaque ligne */
    FILE *f = ouvrir_fichier(fichier);
    char vehicule[16];
    long id;
    int annee, location, user, gravite, genre, naissance, purpose;

    while (fscanf(f, "%d;%ld;%15[^;];%d;%d;%d;%d;%d;%d",
                  &annee, &id, vehicule, &location, &user, &gravite, &genre, &naissance, &purpose) == 9) {
        long long cle = annee * FACTEUR + id;

        if (id < 0 || id >= FACTEUR) {
            printf("Erreur : identifiant d'accident invalide\n");
            exit(1);
        }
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
        ajouter_victime(dernier, annee, naissance, vehicule, purpose,
                        user, genre, gravite);
    }
    verifier_fin(f);
    fclose(f);

    menu_crash(racine);
    liberer_accidents(racine);
}

/* ================= MAIN ================= */

int main(int argc , char *argv[]) {

    if(argc != 3 ) {
        printf("Erreur lors de l'éxecution\n");
        exit(1);
    }
    if(strcmp(argv[1],"YEAR_DATA")==0){
        Year_data(argv[2]);
    }
    else if(strcmp(argv[1],"AGE_DATA")==0){
        Age_data(argv[2]);
    }
    else if(strcmp(argv[1],"CRASH_DATA")==0){
        Crash_data(argv[2]);
    }
    else{
        printf("\n Erreur \n");
        exit(1);
    }
    return 0;
}
