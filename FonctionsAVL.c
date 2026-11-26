#include "Fonctions.h"

AVL* creerAVL(Stats n) { 
	/*Fonction qui permet la création d'un AVL contenant dans ses noeuds, une liste chainée de véhicule contenant une liste chainée de victimes*/
	AVL* a = malloc(sizeof(AVL));
	if (a == NULL) {
		printf("Malloc corrompu creerAVL\n");
		exit(99);
	}
	a->annee = n.annee;
	a->id_collision = n.id_collision;
	a->vehicules = creerVehicule(n); 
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
    if (a->eq == 2) {
        if (a->d->eq >= 0) 
            a = rotationG(a);
        else 
            a = doubleRotationG(a);
    }
    else if (a->eq == -2) {
        if (a->g->eq <= 0) 
            a = rotationD(a);
        else 
            a = doubleRotationD(a);
    }
    return a;
}

AVL* insertionAVL(AVL* a, Stats n, int* h) {
	/*Fonction qui permet d'insérer une victime dans un AVL et rééquilibre l'arbre si besoin*/
	if (a == NULL){
		*h = 1; 
		return creerAVL(n);
	}
	else if (n.annee < a->annee || (n.annee == a->annee && n.id_collision < a->id_collision)){
		a->g = insertionAVL(a->g, n, h);
		*h = -*h;
	}
	else if (n.annee > a->annee || (n.annee == a->annee && n.id_collision > a->id_collision)) 
		a->d = insertionAVL(a->d, n, h);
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
	a->vehicules = libererVehicule(a->vehicules);
	free(a);
	return NULL;
}

void affichageAVL(AVL* a, int annee_saisie, int id_saisie) {
	/*Fonction qui permet d'afficher un AVL contenant des listes chainées qui contiennent des listes chainées*/
	
	if (a == NULL) {
	    printf("L'accident %d de l'année %d n'existe pas\n", id_saisie, annee_saisie);
	    return;
	}
	
	else if (annee_saisie < a->annee || (annee_saisie == a->annee && id_saisie < a->id_collision)) 
	    affichageAVL(a->g, annee_saisie, id_saisie);
	
	else if (annee_saisie > a->annee || (annee_saisie == a->annee && id_saisie > a->id_collision)) 
	    affichageAVL(a->d, annee_saisie, id_saisie);
	
	else {
		Vehicule* tmp = a->vehicules;
		Victime* t = tmp->victimes;
		int i = 1, j = 1;
		printf("=== Collision %d (Annee %d) ===\n", a->id_collision, a->annee);
		while (tmp != NULL) {
			j = 1;
			t = tmp->victimes;
			printf("\u250C\u2500  Véhicule %d  \u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2510\n", i);
			printf("\u2502 But du Trajet : ");
			switch (tmp->but_trajet) {
					case -1 : 
						printf("Non renseigné                                        \u2502\n");
						break;
					case 0 : 
						printf("Non renseigné                                        \u2502\n");
						break;
					case 1 : 
						printf("Domicile – travail                                   \u2502\n");
						break;
					case 2 : 
						printf("Domicile – école                                     \u2502\n");
						break;
					case 3 : 
						printf("Courses                                              \u2502\n");
						break;
					case 4 : 
						printf("Déplacement professionnel                            \u2502\n");
						break;
					case 5 : 
						printf("Loisirs                                              \u2502\n");
						break;
					default : 
						printf("Autres                                               \u2502\n");
						break;
				}
				printf("\u251C\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u252C\u2500\u2500\u2500\u2500\u2500\u2500\u2500");
				printf("\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u252C\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u252C\u2500\u2500");
				printf("\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u252C\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2524\n");
				
				printf("\u2502   Victime   \u2502     Rôle     \u2502   Genre   \u2502     Gravité     \u2502    Âge    \u2502\n");
				
				printf("\u251C\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u253C\u2500\u2500\u2500\u2500\u2500\u2500\u2500");
				printf("\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u253C\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u253C\u2500\u2500");
				printf("\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u253C\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2524\n");
			while (t != NULL) {
				printf("\u2502     #%2d     ", j);
				switch (t->type) {
					case 1 : 
						printf("\u2502  Conducteur  \u2502");
						break;
					case 2 : 
						printf("\u2502   Passager   \u2502");
						break;
					case 3 : 
						printf("\u2502    Piéton    \u2502");
						break;
				}
				switch (t->genre) {
					case 1 : 
						printf("   Homme   \u2502");
						break;
					case 2 : 
						printf("   Femme   \u2502");
						break;
				}
				switch (t->gravite) {
					case 1 : 
						printf("     Indemne     \u2502");
						break;
					case 2 : 
						printf("       Mort      \u2502");
						break;
					case 3 : 
						printf("  Blessé léger   \u2502");
						break;
					case 4 : 
						printf("  Blessé grave   \u2502");
						break;
				}
				if(t->age <= 1)
					printf("  %2d an    \u2502\n", t->age);
				else
					printf("  %2d ans   \u2502\n", t->age);
				t = t->next;
				j++;
			}
			i++;
			printf("\u2514\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2534\u2500\u2500\u2500\u2500\u2500\u2500\u2500");
			printf("\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2534\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2534\u2500\u2500");
			printf("\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2534\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2500\u2518\n");
			printf("\n");
			tmp = tmp->next;
		}
	}
}
