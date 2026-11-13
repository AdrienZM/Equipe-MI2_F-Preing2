#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fonctions.h"

Victime* creerVictime(int n) { //A voir en fonction du sujet
	//Fonction qui permet la création d'une liste chainée contenant des entiers
	Victime* v = malloc(sizeof(Victime));
	if (v == NULL) {
		printf("Malloc corrompu creerVictime\n");
		exit(99);
	}
	v->nb = n; //A voir en fonction du sujet
	v->next = NULL;
	return v;
}

Liste1* insertionVictime(Victime* v, int n) { //A voir en fonction du sujet
	/*Fonction qui permet d'insérer    un entier    dans une liste chainée qui contient une liste chainée*/

	if (v == NULL) 
		v = creerVictime(n); //A voir en fonction du sujet
	else {
		Victime* t = v, *nouveau = creerVictime(n); //A voir en fonction du sujet
		while (t->next != NULL)
			t = t->next;
		t->next = nouveau;
		nouveau->back = t;
	}
	return v;
}

Victime* freeVictime(Victime* v){ 
	/*Fonction qui permet de supprimer    un entier    dans une liste chainée qui contient une liste chainée et de récupérer sa valeur*/
	if (v == NULL) {
		printf("Liste vide, impossible de supprimer (freeVictime)\n");
		return liste;
	}
	Victime* t = v;
	v = v->next;
	free(t);
	return v;
}
