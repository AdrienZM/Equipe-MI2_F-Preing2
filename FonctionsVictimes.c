#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fonctions.h"

Victime* creerVictime(Stats n) {
	//Fonction qui permet la création d'une liste chainée contenant les infrmtions d'une victime (age, type, genre et sévérité)
	Victime* v = malloc(sizeof(Victime));
	if (v == NULL) {
		printf("Malloc corrompu creerVictime\n");
		exit(99);
	}
	int num = atoi(n.annee); //transforme char* en int
	v->age = num - n.annee_naissance;
	v->type = n.type;
	v->genre = n.genre;
	v->severite = n.severite;
	v->next = NULL;
	return v;
}

Victime* insertionVictime(Victime* v, Stats n) { 
	/*Fonction qui permet d'insérer une victime à la fin d'une liste chainée*/

	if (v == NULL) 
		v = creerVictime(n);
	else {
		Victime* t = v, *nouveau = creerVictime(n); 
		while (t->next != NULL)
			t = t->next;
		t->next = nouveau;
	}
	return v;
}

Victime* libererVictime(Victime* v){ 
	/*Fonction qui permet de supprimer une victime dans une liste chainée*/
	if (v == NULL) {
		printf("Liste vide, impossible de supprimer (freeVictime)\n");
		return liste;
	}
	Victime* t = v;
	v = v->next;
	free(t);
	return v;
}
