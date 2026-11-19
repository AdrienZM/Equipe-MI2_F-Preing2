#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fonctions.h"

AVL* creerAVL(Stats n) { 
	/*Fonction qui permet la création d'un AVL contenant dans ses noeuds, une liste chainée de véhicule contenant une liste chainée de victimes*/
	AVL* a = malloc(sizeof(AVL));
	if (a == NULL) {
		printf("Malloc corrompu creerAVL\n");
		exit(99);
	}
	a.annee = n.annee;
	a->cle = n.id_collision;
	a->liste = creerVehicule(n); 
	a->g = NULL;
	a->d = NULL;
	return a;
}

AVL* rotationG(AVL* a) {
	/*Fonction qui permet d'effectuer une rotation à gauche sur un AVL*/
	if (a == NULL)
		return a;
	AVL* pivot;
	int eq_a, eq_p;
	
	pivot = a->fd;
	a->fd = pivot->fg;
	pivot->fg = a;
	eq_a = a->eq;
	eq_p = pivot->eq;
	a->eq = eq_a - fmax(eq_p, 0) - 1;
	pivot->eq = fmin(eq_a - 2, fmin(eq_a + eq_p - 2, eq_p - 1));
	return pivot;
}

AVL* rotationD(AVL* a) {
	/*Fonction qui permet d'effectuer une rotation à droite sur un AVL*/
	if (a == NULL)
		return a;
	AVL* pivot;
	int eq_a, eq_p;
	
	pivot = a->fg;
	a->fg = pivot->fd;
	pivot->fd = a;
	eq_a = a->eq;
	eq_p = pivot->eq;
	a->eq = eq_a - fmin(eq_p, 0) + 1;
	pivot->eq = fmax(eq_a + 2, fmax(eq_a + eq_p + 2, eq_p + 1));
	return pivot;
}

AVL* doubleRotationG(AVL* a) {
	/*Fonction qui permet d'effectuer une double rotation à gauche sur un AVL*/
	a->fd = rotationD(a->fd);
	return rotationG(a);
}

AVL* doubleRotationD(AVL* a) {
	/*Fonction qui permet d'effectuer une double rotation à droite sur un AVL*/
	a->fg = rotationG(a->fg);
	return rotationD(a);
}

AVL* equilibrage(AVL* a) {
	/*Fonction qui permet d'équilibrer un AVL*/
    if (a == NULL)
        return NULL;
    if (a->eq == 2) {
        if (a->fd->eq >= 0) 
            a = rotationG(a);
        else 
            a = DoubleRotationG(a);
    }
    else if (a->eq == -2) {
        if (a->fg->eq <= 0) 
            a = rotationD(a);
        else 
            a = DoubleRotationD(a);
    }
    return a;
}

AVL* insertionAVL(AVL* a, Stats n, int* h) {
	/*Fonction qui permet d'insérer une victime dans un AVL et rééquilibre l'arbre si besoin*/
	if (a == NULL){
		*h = 1; 
		return creerAVL(n);
	}
	else if (n.annee < a->annee || n.id_collision < a->id_collision)
		a->fg = insertionAVL(a->fg, n, h);
		*h = -*h;
	}
	else if (n.annee > a->annee || n.id_collision > a->id_collision) 
		a->fd = insertionAVL(a->fd, n, h);
	else {
		*h = 0; 
		a->vehicules = insertionVehicule(a->vehicules, n);
		return a;
	}
	if (*h != 0){
		a->eq += *h;
		a = equilibrage(a);
		if (a->eq == 0)
			*h = 0;
		else if (a->eq == 1 || a->eq == -1)
			*h = 1;
	}
	return a;
}

AVL* libererAVL(AVL* a) {
	/*Fonction qui permet de libérer tous les noeuds d'un AVL*/
	if (a == NULL)
		return a;
	a->g = libererAVL(a->g);
	a->d = libererAVL(a->d);
	AVL* t = a;
	while (t->vehicules != NULL)
		t->vehicules = libererVehicule(t->vehicules);
	free(a);
	return a;
}

void affichage(AVL* a) {
	/*Fonction qui permet d'afficher un AVL contenant des listes chainées qui contiennent des listes chainées*/
	if (a != NULL) {
		Vehicule* tmp = a->vehicules;
		Victime* t = tmp->victimes;
		int i = 1, j = 1;
		while (tmp != NULL) {
			j = 1;
			while (t != NULL) {
				printf("Victime %d : \n", j)
				switch (t->type) {
					case 1 : 
						printf("	Conducteur | ");
						break;
					case 2 : 
						printf("	Passager | ");
						break;
					case 3 : 
						printf("	Piéton | ");
						break;
				}
				switch (t->genre) {
					case 1 : 
						printf("Homme | ");
						break;
					case 2 : 
						printf("Femme | ");
						break;
				}
				switch (t->severite) {
					case 1 : 
						printf("Indemne | ");
						break;
					case 2 : 
						printf("Mort | ");
						break;
					case 3 : 
						printf("Blessé léger | ");
						break;
					case 4 : 
						printf("Blessé grave | ");
						break;
				}
				printf("Age : %d", t->age);
				t = t->next;
				j++;
			}
			i++;
			printf("\n");
			tmp = tmp->next;
		}
		affichage(a->g);
		affichage(a->d);
	}
}
