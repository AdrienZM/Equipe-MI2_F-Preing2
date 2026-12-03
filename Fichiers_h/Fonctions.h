#ifndef FONCTIONS_H
#define FONCTIONS_H

#include "Structures.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Mode Year Data
int choixAnnee();
char menuTab();
void afficheTabStats(int tab[20][5], int an);
int existe(FILE* f, int annee, int id);
int executer_annee_data(char *argv);

// Mode Age Data

Liste *creerListe(Stats n);

Liste* AjoutDonnees(Liste *liste, Stats n);
Liste* rechercheAge(Liste*l, int valeur);

void libererListe(Liste*l);
Liste* insertionListe(Liste *l, Stats n);
float pourcentage(float val, float tot);
void afficherListe(Liste* l, char choix, int genre, int type);
int executer_age_data(char *nom_fichier);

// Mode Crash Data
// Fonctions Victime

Victime* creerVictime(Stats n);
Victime* insertionVictime(Victime* v, Stats n);
Victime* libererVictime(Victime* v);

// Fonctions Vehicule

Vehicule* creerVehicule(Stats n);
Vehicule* insertionVehicule(Vehicule* liste, Stats n);
Vehicule* libererVehicule(Vehicule* liste);

// Fonctions AVL

AVL* creerAVL(Stats n);
AVL* rotationG(AVL* a);
AVL* rotationD(AVL* a);
AVL* doubleRotationG(AVL* a);
AVL* doubleRotationD(AVL* a);
AVL* equilibrage(AVL* a);
AVL* insertionAVL(AVL* a, Stats n, int* h);
AVL* libererAVL(AVL* a);
void affichageAVL(AVL* a, int annee_saisie, int id_saisie);
int executer_crash_data(char *argv);

// Fonction Commun

void viderBuffer();
int afficherMenu();

#endif
