#ifndef FONCTIONS_H
#define FONCTIONS_H

#include "Structure.h"

// Fonctions Victime

Victime* creerVictime(int n);// à changer (type n)
Victime* insertionVictime(Victime* v, int n); // à changer (type n)
Victime* libererVictime(Victime* v);

// Fonctions Vehicule

Vehicule* creerVehicule(int n);// à changer (type n)
Vehicule* insertionListe2(Vehicule* liste, int n);// à changer (type n)
Vehicule* libererVehicule(Vehicule* liste);

// Fonctions AVL

AVL* creerAVL(int n);// à changer (type n)
AVL* rotationG(AVL* a);
AVL* rotationD(AVL* a);
AVL* doubleRotationG(AVL* a);
AVL* doubleRotationD(AVL* a);
AVL* equilibrage(AVL* a);
AVL* insertionAVL(AVL* a, int n, int* h);// à changer (type n)
AVL* libererAVL(AVL* a);


void affichage(AVL* a);

// Fonction Commun

void videBuffer();

#endif
