#include "Fonctions.h"

Victime* creerVictime(Stats n) {
	//Fonction qui permet la création d'une liste chainée contenant les infrmtions d'une victime (age, type, genre et sévérité)
	Victime* v = malloc(sizeof(Victime));
	if (v == NULL) {
		printf("Malloc corrompu creerVictime\n");
		exit(99);
	}
	v->age = n.annee - n.annee_naissance;
	v->type = n.type;
	v->genre = n.genre;
	v->gravite = n.gravite;
	v->next = NULL;
	return v;
}

Victime* insertionVictime(Victime* v, Stats n) { 
	/*Fonction qui permet d'insérer une victime à la fin d'une liste chainée*/
    Victime *nouveau = creerVictime(n);
	if (v == NULL) 
		v = nouveau;
	else
        nouveau->next = v;
	return nouveau;
}

Victime* libererVictime(Victime* v){ 
	/*Fonction qui permet de supprimer une victime dans une liste chainée*/
	while (v != NULL) {
        Victime* t = v->next;
        free(v);
        v = t;
    }
    return NULL;
}
