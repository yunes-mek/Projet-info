#include <stdlib.h>
#include "age_data.h"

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
int valeur_filtree(int type, int genre, MaillonAge* m){
    if(m==NULL){
        return 0;
    }
    if (type==1){
        if(genre==1){ return m->conudcteurs_hommes ; }
        if(genre==2){ return m->conudcteurs_femmes ; }
        return m->conducteurs ;
    }
    if (type==2){
        if(genre==1){ return m->passagers_hommes ; }
        if(genre==2){ return m->passagers_femmes ; }
        return m->passagers ;
    }
    if (type==3){
        if(genre==1){ return m->pietons_hommes ; }
        if(genre==2){ return m->pietons_femmes ; }
        return m->pietons ;
    }
    if (type==0){
        if(genre==1){ return m->hommes ; }
        if(genre==2){ return m->femmes ; }
    }
    return m->total
}

long somme_totale_filtree(MaillonAge *tete, int type, int genre){
    long somme = 0;
    MaillongAge *courant= tete ;
    while(courant != NULL){
        somme = somme + valeur_filtree(courant,type,genre);
        courant = courant->suivant;
    }
    return somme;
}

void afficher_pyramide_age(MaillongAge *tete, int type, int genre){
    int total = somme_totale_filtree(tete,type,genre);
    if(tete == NULL || total == 0){
        printf("erreur d'affichage");
        return;
    }
    printf("pyramide des ages, somme total filtrée : %d",total);
    MaillonAge* courant=tete;
    while(courant!= NULL){
        int val=valeur_filtree(type,genre,m);
        float pourcentage = (val / total)*100;
          printf(" %d ans : %f",courant->age,)
        for(int i=0,i<pourcentage,i++){
            printf("=");
        }
        printf("|");
        printf("\n");
        courant=courant->suivant;
    }
    
    

    

