#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fonctions.h"

AVL* creerAVL(int n) { //A voir en fonction du sujet
	//Fonction qui permet la création d'un AVL contenant dans ses noeuds, une liste chainée contenant une autre liste chainée
	AVL* a = malloc(sizeof(AVL));
	if (a == NULL) {
		printf("Malloc corrompu creerAVL\n");
		exit(99);
	}
	a->liste = creerListe2(n); //A voir en fonction du sujet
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

AVL* DoubleRotationG(AVL* a) {
	/*Fonction qui permet d'effectuer une double rotation à gauche sur un AVL*/
	a->fd = rotationD(a->fd);
	return rotationG(a);
}

AVL* DoubleRotationD(AVL* a) {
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

AVL* insertionAVL(AVL* a, int n, int* h) { //A voir en fonction du sujet (type de n)
	/*Fonction qui permet d'insérer un entier dans un AVL et rééquilibre l'arbre*/
	if (a == NULL){
		*h = 1; 
		return creerAVL(n);
	}
	else if (n < a->nb){ //A voir en fonction du sujet
		a->fg = insertionAVL(a->fg, n, h);
		*h = -*h;
	}
	else if (n > a->nb) //A voir en fonction du sujet
		a->fd = insertionAVL(a->fd, n, h);
	else {
		*h = 0; 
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

AVL* suppMinAVL(AVL* a, int* h, int* p) { //A voir en fonction du sujet (type de p)
	/*Fonction qui permet de supprimer un entier dans un AVL et rééquilibre l'arbre*/
	AVL* t;
	if (a->fg == NULL){
		*p = a->nb; //A voir en fonction du sujet
		*h = -1;
		t = a;
		a = a->fd;
		free(t);
		return a;
	}
	else {
		a->fg = suppMinAVL(a->fg, h, p);
		*h = -*h;
	}
	if (*h != 0){
		a->eq += *h;
		a = equilibrage(a);
		if (a->eq == 0)
			*h = -1;
		else
			*h = 0;
	}
	return a;
}

AVL* suppAVL(AVL* a, int n, int* h) { //A voir en fonction du sujet (type de n)
	/*Fonction qui permet de supprimer un entier dans un AVL et rééquilibre l'arbre*/
	if (a == NULL){
		*h = 0;
		return a;
	}
	else if (n < a->nb){ //A voir en fonction du sujet
		*h = -*h;
		a->fg = suppAVL(a->fg, n, h);
	}
	else if (n > a->nb) //A voir en fonction du sujet
		a->fd = suppAVL(a->fd, n, h);
	else if (a->fd != NULL){
		a->fd = suppMinAVL(a->fd, h, &a->nb);
	}
	else {
		AVL* t = a;
		a = a->fg;
		free(t);
		*h = -1;
		return a;
	}
	if (*h != 0){
		a->eq += *h;
		a = equilibrage(a);
		if (a->eq == 0)
			*h = 1;
		else
			*h = 0;
	}
	return a;
}

void affichage(AVL* a) {
	/*Fonction qui permet d'afficher un AVL contenant des listes chainées qui contiennent des listes chainées*/
	if (a != NULL) {
		Liste2* tmp = a->liste;
		Liste1* t = tmp->L;
		while (tmp != NULL) {
			while (t != NULL) {
				printf("%d ", t->nb);
				t = t->next;
			}
			printf("\n");
			tmp->tmp->next;
		}
		affichage(a->g);
		affichage(a->d);
	}
}
