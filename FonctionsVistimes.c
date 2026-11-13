#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fonctions.h"

Liste1* creerListe1(int n) { //A voir en fonction du sujet
	//Fonction qui permet la création d'une liste chainée contenant des entiers
	Liste1* liste = malloc(sizeof(Liste1));
	if (liste == NULL) {
		printf("Malloc corrompu creerListe1\n");
		exit(99);
	}
	liste->nb = n; //A voir en fonction du sujet
	liste->next = NULL;
	liste->back = NULL;
	return liste;
}

Liste1* insertionListe1(Liste1* liste, int n) { //A voir en fonction du sujet
	/*Fonction qui permet d'insérer    un entier    dans une liste chainée qui contient une liste chainée*/

	if (liste == NULL) 
		liste = creerListe1(n); //A voir en fonction du sujet
	else {
		Liste1* t = liste, *nouveau = creerListe1(n); //A voir en fonction du sujet
		while (t->next != NULL)
			t = t->next;
		t->next = nouveau;
		nouveau->back = t;
	}
	return liste;
}

Liste1* supprimerListe1(Liste1* liste, int n, int* val){ //A voir en fonction du sujet
	/*Fonction qui permet de supprimer    un entier    dans une liste chainée qui contient une liste chainée et de récupérer sa valeur*/
	if (liste == NULL) {
		printf("Liste vide, impossible de supprimer (supprimerListe1)\n");
		return liste;
	}
	if (val == NULL) {
		printf("Pointeur val nul (supprimerListe1)\n");
		exit(98);
	}
	Liste1* t = liste;
	*val = -1; //A voir en fonction du sujet
	if (liste->nb == n) { //A voir en fonction du sujet
		liste = liste->next;
		if (liste != NULL)
			liste->back = NULL;
		*val = t->nb; //A voir en fonction du sujet
		free(t);
	}
	else {
		while (t->next != NULL && t->next->nb != n) //A voir en fonction du sujet
			t = t->next;
		if (t->next == NULL) {
			if (t->nb == n){ //A voir en fonction du sujet
				Liste1* tmp = t->back;
				tmp->next = NULL;
				*val = t->nb; //A voir en fonction du sujet
				free(t);
			}
			else
				printf("Element non trouvé");
		}
		else {
			Liste1* tmp = t->next;
			t->next = tmp->next;
			if (tmp->next != NULL)
				tmp->next->back = t;
			*val = tmp->nb; //A voir en fonction du sujet
			free(tmp);
		}
	}
	return liste;
}
