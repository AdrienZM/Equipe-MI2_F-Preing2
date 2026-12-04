#ifndef FONCTIONS_H
#define FONCTIONS_H

#include "Structures.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

//Fonctions de création
Liste *creerListe(Stats n);
Victime* creerVictime(Stats n);
Vehicule* creerVehicule(Stats n);
AVL* creerAVL(Stats n);


//Fonctions d'insertion
Liste* AjoutDonnees(Liste *liste, Stats n);
Liste* insertionListe(Liste *l, Stats n);
Victime* insertionVictime(Victime* v, Stats n);
Vehicule* insertionVehicule(Vehicule* liste, Stats n);
AVL* insertionAVL(AVL* a, Stats n, int* h);


//Fonctions pour libérer la mémoire
void libererListe(Liste*l);
Victime* libererVictime(Victime* v);
Vehicule* libererVehicule(Vehicule* liste);
AVL* libererAVL(AVL* a);


//Fonctions d'affichage
int afficherMenu();
int choixAnnee();
char menuTab();
void afficheTabStats(int tab[20][5], int an);
void afficherListe(Liste* l, char choix, int genre, int type);
void graphique(float total, float valeur);
void affichageAVL(AVL* a, int annee_saisie, int id_saisie);


//Fonctions diverses
int existe(FILE* f, int annee, int id);
float pourcentage(float val, float tot);
void viderBuffer();
AVL* rotationG(AVL* a);
AVL* rotationD(AVL* a);
AVL* doubleRotationG(AVL* a);
AVL* doubleRotationD(AVL* a);
AVL* equilibrage(AVL* a);


//Fonctions pour exécuter les modes
int executer_annee_data(char *argv);
int executer_age_data(char *nom_fichier);
int executer_crash_data(char *argv);

#endif
