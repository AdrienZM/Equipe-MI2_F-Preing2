#ifndef FONCTIONS_H
#define FONCTIONS_H

#include "Structures.h"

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


void affichage(AVL* a);

// Fonction Commun

void videBuffer();

#endif
