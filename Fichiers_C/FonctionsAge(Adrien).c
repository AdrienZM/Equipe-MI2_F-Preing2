#include "Fonctions.h"

Liste *creerListe(Stats n) {
	Liste *nouveau = malloc(sizeof(Liste)); 
	if (nouveau == NULL) { 
		printf("Erreur.\n"); 
		exit(1); 
	}
	nouveau->d.conducteur_h = 0;
	nouveau->d.conducteur_f = 0;
	nouveau->d.conducteur_a = 0;
	
	nouveau->d.passager_h = 0;
	nouveau->d.passager_f = 0;
	nouveau->d.passager_a = 0;
	
	nouveau->d.pieton_h = 0;
	nouveau->d.pieton_f = 0;
	nouveau->d.pieton_a = 0;
	
	nouveau->age = n.annee - n.annee_naissance;
	nouveau->suivant = NULL; 
	return nouveau ; 
}

Liste* AjoutDonnees(Liste *liste, Stats n) {
    if (liste == NULL)
        liste = creerListe(n);
    switch(n.genre) {
	    case 0 : 
	        switch(n.type) {
	            case 1 : liste->d.conducteur_a ++ ; break;
	            case 2 : liste->d.passager_a ++ ; break;
	            case 3 : liste->d.pieton_a ++ ; break;
	        }
	        break;
	    case 1 : 
	        switch(n.type) {
	            case 1 : liste->d.conducteur_h ++ ; break;
	            case 2 : liste->d.passager_h ++ ; break;
	            case 3 : liste->d.pieton_h ++ ; break;
	        }
	        break; 
	    case 2 : 
	        switch(n.type) {
	            case 1 : liste->d.conducteur_f ++ ; break;
	            case 2 : liste->d.passager_f ++ ; break;
	            case 3 : liste->d.pieton_f ++ ; break;
	        }
	        break;
	}
	return liste;
}

Liste* insertionListe(Liste *l, Stats n) {
    int a = n.annee - n.annee_naissance;
    if (l == NULL)
        return AjoutDonnees(l, n);

	else if (a < l->age) { //ajout au début
		Liste* nouveau = AjoutDonnees(NULL, n);
		nouveau->suivant = l;
		return nouveau;
	}
	else if (a == l->age) { //le véhicule recherché est le premier de la liste
		l = AjoutDonnees(l, n);
		return l;
	}
	else {
		Liste* t = l;
		while (t->suivant != NULL && t->suivant->age < a)
			t = t->suivant;
			
		if (t->suivant == NULL) //ajout à la fin
			t->suivant = AjoutDonnees(t->suivant, n);
		
		else if (t->suivant->age > a) { //ajout au milieu
			Liste *tmp = AjoutDonnees(NULL, n);
			tmp->suivant = t->suivant;
			t->suivant = tmp;
		}
		else 
		    t->suivant = AjoutDonnees(t->suivant, n); //ajout à un âge déjà créer
	}
	return l;
}

void afficherListe(Liste* l, int choix, int parametre) {
	if (l != NULL) {
		printf("========= Age : %d =========\n", l->age);
		switch(choix) {
			case 1 : //type de personnes
				float nb_tot_cond = l->d.conducteur_a + l->d.conducteur_f + l->d.conducteur_h;
				float nb_tot_pas = l->d.passager_a + l->d.passager_f + l->d.passager_h;
				float nb_tot_pie = l->d.pieton_a + l->d.pieton_f + l->d.pieton_h;
				switch(parametre) {
					case 0 : 
						printf("- %.2f %% des conducteurs sont des hommes.\n", (l->d.conducteur_h / nb_tot_cond)*100);
						printf("- %.2f %% des conducteurs sont des femmes.\n", (l->d.conducteur_f / nb_tot_cond)*100);
						printf("- %.2f %% des conducteurs n'ont pas renseigné leur genre.\n\n", (l->d.conducteur_a / nb_tot_cond)*100);
						
						printf("- %.2f %% des passagers sont des hommes.\n", (l->d.passager_h / nb_tot_pas)*100);
						printf("- %.2f %% des passagers sont des femmes.\n", (l->d.passager_f / nb_tot_pas)*100);
						printf("- %.2f %% des passagers n'ont pas renseigné leur genre.\n\n", (l->d.passager_a / nb_tot_pas)*100);
						
						printf("- %.2f %% des piétons sont des hommes.\n", (l->d.pieton_h / nb_tot_pie)*100);
						printf("- %.2f %% des piétons sont des femmes.\n", (l->d.pieton_f / nb_tot_pie)*100);
						printf("- %.2f %% des piétons n'ont pas renseigné leur genre.\n\n", (l->d.pieton_a / nb_tot_pie)*100);
						break;
					case 1 : //hommes
						printf("- %.2f %% des conducteurs sont des hommes.\n", (l->d.conducteur_h / nb_tot_cond)*100);
						printf("- %.2f %% des passagers sont des hommes.\n", (l->d.passager_h / nb_tot_pas)*100);
						printf("- %.2f %% des piétons sont des hommes.\n", (l->d.pieton_h / nb_tot_pie)*100);
						break;
					case 2 : //femmes
						printf("- %.2f %% des conducteurs sont des femmes.\n", (l->d.conducteur_f / nb_tot_cond)*100);
						printf("- %.2f %% des passagers sont des femmes.\n", (l->d.passager_f / nb_tot_pas)*100);
						printf("- %.2f %% des piétons sont des femmes.\n", (l->d.pieton_f / nb_tot_pie)*100);
						break;
					case 3 : //autres
						printf("- %.2f %% des conducteurs n'ont pas renseigné leur genre.\n\n", (l->d.conducteur_a / nb_tot_cond)*100);
						printf("- %.2f %% des passagers n'ont pas renseigné leur genre.\n\n", (l->d.passager_a / nb_tot_pas)*100);
						printf("- %.2f %% des piétons n'ont pas renseigné leur genre.\n\n", (l->d.pieton_a / nb_tot_pie)*100);
						break;
				}
				break;
			case 2 : //genre
				float nb_tot_h = l->d.pieton_h + l->d.passager_h + l->d.conducteur_h;
				float nb_tot_f = l->d.pieton_f + l->d.passager_f + l->d.conducteur_f;
				float nb_tot_a = l->d.pieton_a + l->d.passager_a + l->d.conducteur_a;
				switch(parametre) {
					case 0 : 
						printf("- %.2f %% des hommes sont des conducteurs.\n", (l->d.conducteur_h / nb_tot_h)*100);
						printf("- %.2f %% des hommes sont des passagers.\n", (l->d.passager_h / nb_tot_h)*100);
						printf("- %.2f %% des hommes sont des piétons.\n\n", (l->d.pieton_h / nb_tot_h)*100);
						
						printf("- %.2f %% des femmes sont des conducteurs.\n", (l->d.conducteur_f / nb_tot_f)*100);
						printf("- %.2f %% des femmes sont des passagers.\n", (l->d.passager_f / nb_tot_f)*100);
						printf("- %.2f %% des femmes sont des piétons.\n\n", (l->d.pieton_f / nb_tot_f)*100);
						
						printf("- %.2f %% des personnes n'ayant pas renseigné leur genre sont des conducteurs.\n", (l->d.conducteur_a / nb_tot_a)*100);
						printf("- %.2f %% des personnes n'ayant pas renseigné leur genre sont des passagers.\n", (l->d.passager_a / nb_tot_a)*100);
						printf("- %.2f %% des personnes n'ayant pas renseigné leur genre sont des piétons.\n\n", (l->d.pieton_a / nb_tot_a)*100);
						break;
					case 1 : //conducteurs
						printf("- %.2f %% des hommes sont des conducteurs.\n", (l->d.conducteur_h / nb_tot_h)*100);
						printf("- %.2f %% des femmes sont des conducteurs.\n", (l->d.conducteur_f / nb_tot_f)*100);
						printf("- %.2f %% des personnes n'ayant pas renseigné leur genre sont des conducteurs.\n", (l->d.conducteur_a / nb_tot_a)*100);
						break;
					case 2 : //passagers
						printf("- %.2f %% des hommes sont des passagers.\n", (l->d.passager_h / nb_tot_h)*100);
						printf("- %.2f %% des femmes sont des passagers.\n", (l->d.passager_f / nb_tot_f)*100);
						printf("- %.2f %% des personnes n'ayant pas renseigné leur genre sont des passagers.\n", (l->d.passager_a / nb_tot_a)*100);
						break;
					case 3 : //piétons
						printf("- %.2f %% des hommes sont des piétons.\n\n", (l->d.pieton_h / nb_tot_h)*100);
						printf("- %.2f %% des femmes sont des piétons.\n\n", (l->d.pieton_f / nb_tot_f)*100);
						printf("- %.2f %% des personnes n'ayant pas renseigné leur genre sont des piétons.\n\n", (l->d.pieton_a / nb_tot_a)*100);
						break;
				}
				break;
		}
	afficherListe(l->suivant, choix, parametre);
	}
}

void libererListe(Liste* l) {
	if (l != NULL) {
		Liste* l1 = l;
		l = l->suivant;
		free(l1);
		libererListe(l);
	}
}

int executer_age_data(char *nom_fichier) {
	FILE *fichier = fopen(nom_fichier, "r"); 
	
	if (fichier == NULL) { 
		printf ("Erreur d'ouverture de fichier .\n"); 
		return 0;
	}
	
	char ligne [512];
	fgets(ligne, sizeof(ligne),fichier);
	Stats lecture;
	
	Liste* liste = NULL;
	while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &lecture.annee, &lecture.id_collision, &lecture.id_vehicule, &lecture.localisation, &lecture.type, &lecture.gravite, &lecture.genre, &lecture.annee_naissance, &lecture.but_trajet) == 9) {
		liste = insertionListe(liste, lecture);
	}
	int parametre = 0;
	char c, choix;
	printf("Quelles statistiques voulez-vous consulter ? Genre : 'g' ; Types de personnes : 't'\n");
	do {
		if (scanf(" %c", &choix) != 1) {
			printf("\nErreur de saisie. Réessayer.\n");
			viderBuffer();
			choix = 'e';
		}
		else if (choix != 'g' && choix != 't') {
			printf("Mauvaise saisie. Réessayer.\n");
			choix = 'e';
		}
		viderBuffer();
	} while (choix != 'g' && choix != 't');
	printf("Voulez - vous choisir un filtre ? Oui : 'o' ; Non : 'n'\n");
	do {
		if (scanf(" %c", &c) != 1) {
			printf("\nErreur de saisie. Réessayer.\n");
			viderBuffer();
			c = 'e';
		}
		else if (c != 'o' && c != 'n') {
			printf("Mauvaise saisie. Réessayer.\n");
			c = 'e';
		}
		viderBuffer();
	} while (c != 'o' && c != 'n');
	
	do {
		if (c == 'o') {
			printf("Avec quel fitre voulez-vous voir les données :\n");
			printf(" - Homme : 1\n - Femme : 2\n - Autre : 3\n - Conducteur : 4\n - Passager : 5\n - Piétons : 6\n");
			if (scanf("%d", &parametre) != 1) {
				printf("\nErreur de saisie. Réessayer.\n");
				viderBuffer();
				parametre = -1;
			}
			else if (parametre < 0 || parametre > 6) {
				printf("Mauvaise saisie. Réessayer.\n");
				parametre = -1;
			}
		}
		else
			parametre = 0;
	} while (parametre < 0 || parametre > 6);
	int n;
	if (choix == 't') {
		parametre -= 3;
		n = 1;
	}
	else
		n = 2;
	afficherListe(liste, n, parametre);
	fclose(fichier);
	libererListe(liste);
	return 1;
}
