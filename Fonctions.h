#ifndef FONCTIONS_H
#define FONCTIONS_H

#include "Structure.h"

// Fonctions Liste 1

Liste1* creerListe1(int n);
Liste1* insertionListe1(Liste1* liste, int n);
Liste1* supprimerListe1(Liste1* liste, int n, int* val);

// Fonctions Liste 2

Liste2* creerListe2(int n);
Liste2* insertionListe2(Liste2* liste, int n);
Liste2* supprimerListe2(Liste2* liste, int n, int* val);

// Fonctions AVL

AVL* creerAVL(int n);
AVL* rotationG(AVL* a);
AVL* rotationD(AVL* a);
AVL* DoubleRotationG(AVL* a);
AVL* DoubleRotationD(AVL* a);
AVL* equilibrage(AVL* a);
AVL* insertionAVL(AVL* a, int n, int* h);
AVL* suppMinAVL(AVL* a, int* h, int* p);
AVL* suppAVL(AVL* a, int n, int* h);


void affichage(AVL* a);

#endif
