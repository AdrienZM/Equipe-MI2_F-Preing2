#include "Fonctions.h"

void viderBuffer() {
	/*Fonction qui permet de vider le buffer des scanfs*/
    int c;
	while((c = getchar()) != '\n' && c != EOF);
}

int existe(FILE* f, int annee, int id) {
	/*Fonction qui permet de vérifier si un couple année id existe dasn un fichier texte f*/
    int a, b; //annee, id
    while(fscanf(f, "%d %d", &a, &b) == 2) {
        if (a == annee && b == id)
            return 1;
    }
    return 0;
}

float pourcentage(float valeur, float total) {
	/*Fonction qui permet de calculer un pourcentage*/
    if (total == 0)
        return 0;
    return (valeur / total) * 100;
}

AVL* rotationG(AVL* a) {
	/*Fonction qui permet d'effectuer une rotation à gauche sur un AVL*/
	if (a == NULL)
		return a;
	AVL* pivot;
	int eq_a, eq_p;
	
	pivot = a->d;
	a->d = pivot->g;
	pivot->g = a;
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
	
	pivot = a->g;
	a->g = pivot->d;
	pivot->d = a;
	eq_a = a->eq;
	eq_p = pivot->eq;
	a->eq = eq_a - fmin(eq_p, 0) + 1;
	pivot->eq = fmax(eq_a + 2, fmax(eq_a + eq_p + 2, eq_p + 1));
	return pivot;
}

AVL* doubleRotationG(AVL* a) {
	/*Fonction qui permet d'effectuer une double rotation à gauche sur un AVL*/
	a->d = rotationD(a->d);
	return rotationG(a);
}

AVL* doubleRotationD(AVL* a) {
	/*Fonction qui permet d'effectuer une double rotation à droite sur un AVL*/
	a->g = rotationG(a->g);
	return rotationD(a);
}

AVL* equilibrage(AVL* a) {
	/*Fonction qui permet d'équilibrer un AVL*/
    if (a == NULL)
        return NULL;
    if (a->eq >= 2) {
    	if (a->d == NULL)
            return a;
        else if (a->d->eq >= 0) 
            a = rotationG(a);
        else 
            a = doubleRotationG(a);
    }
    else if (a->eq <= -2) {
    	if (a->g == NULL)
            return a;
        else if (a->g->eq <= 0) 
            a = rotationD(a);
        else 
            a = doubleRotationD(a);
    }
    return a;
}
