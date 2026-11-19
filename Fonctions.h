#ifndef FONCTIONS_H
#define FONCTIONS_H

#include "Structures.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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


void affichage(AVL* a, int annee_saisie, int id_saisie);

// Fonction Commun

void videBuffer();

#endif
