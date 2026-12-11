# CrashTech

Présentation du projet

Ce projet est une application réalisée en langage C dans le terminal.
Elle analyse un fichier .csv contenant des accidents de la route.

Le programme possède trois modes :

-YEAR_DATA : statistiques par année

-AGE_DATA : pyramide des âges

-CRASH_DATA : recherche d'un accident

FONCTIONNALITES

Mode YEAR_DATA

-choisir une année entre 2005 et 2024

-afficher le nombre d'accidents

-afficher le nombre de morts, d'indemnes, de blessés graves et de blessés légers

Mode AGE_DATA

-afficher une pyramide des âges en pourcentages

-filtrer par type de personne (conducteur, passager, piéton)

-filtrer par genre (homme, femme)

Mode CRASH_DATA

-chercher un accident avec son année et son identifiant

-afficher les véhicules de l'accident et leur type de trajet

-afficher les victimes de chaque véhicule (âge, genre, gravité)

STRUCTURE DU PROJET

Fichier / Rôle

main.c / tout le programme (les 3 modes et le main)

makefile / compilation automatique

README.md / explications du projet

Comment l'utiliser ?

Etape 1: Faites "make" dans le terminal

Etape 2: Lancez le programme avec le mode et le fichier de données
./exec YEAR_DATA data.csv
./exec AGE_DATA data.csv
./exec CRASH_DATA data.csv

Etape 3: Utilisez le menu qui s'affiche (tapez un numéro puis Entrée, 0 pour quitter)

Etape 4: Conduisez prudemment ! Derrière chaque ligne du fichier, il y a une vraie personne. Sur la route, un peu de prudence peut éviter bien des drames.