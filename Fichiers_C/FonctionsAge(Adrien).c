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

float pourcentage(float valeur, float total) {
    if (total == 0)
        return 0;
    return (valeur / total) * 100;
}

void afficherListe(Liste* l, char choix, int genre, int type) {
    if (l == NULL)
        return;

    printf("\n========== AGE : %d ==========\n", l->age);
    // Totaux par genre et types
    float total_h = l->d.conducteur_h + l->d.passager_h + l->d.pieton_h;
    float total_f = l->d.conducteur_f + l->d.passager_f + l->d.pieton_f;
    float total_a = l->d.conducteur_a + l->d.passager_a + l->d.pieton_a;
    
    float total_cond = l->d.conducteur_h + l->d.conducteur_f + l->d.conducteur_a;
    float total_pas = l->d.passager_h + l->d.passager_f + l->d.passager_a;
    float total_pie = l->d.pieton_h + l->d.pieton_f + l->d.pieton_a;
                    
    float total = total_h + total_f + total_a;

    //statistiques par type
    if (choix == 't') {
        printf("\n--- Statistiques par type ---\n");
        if (type == 0 || type == 1) { //0 : tous ; 1 : conducteurs
        
            if (genre == 0) //sans filtre sur le type
                printf("Conducteurs : %.2f %%\n", pourcentage(total_cond, total));
            
            else if (genre == 1) //hommes
                printf("Hommes conducteurs : %.2f %%\n", pourcentage(l->d.conducteur_h, total));
            
            else if (genre == 2) //femmes
                printf("Femmes conductrices : %.2f %%\n", pourcentage(l->d.conducteur_f, total));
            
            else if (genre == 3) //autres
                printf("Autres conducteurs : %.2f %%\n", pourcentage(l->d.conducteur_a, total));
        }

        if (type == 0 || type == 2) { //0 : tous ; 2 : passagers
        
            if (genre == 0) //sans filtre sur le type
                printf("Passagers : %.2f %%\n", pourcentage(total_pas, total));
                
            else if (genre == 1) //hommes
                printf("Hommes passagers : %.2f %%\n", pourcentage(l->d.passager_h, total));
            
            else if (genre == 2) //femmes
                printf("Femmes passagères : %.2f %%\n", pourcentage(l->d.passager_f, total));
            
            else if (genre == 3) //autres
                printf("Autres passagers : %.2f %%\n", pourcentage(l->d.passager_a, total));
        }

        if (type == 0 || type == 3) { //0 : tous ; 3 : piétons
        
            if (genre == 0) //sans filtre sur le type
                printf("Piétons : %.2f %%\n", pourcentage(total_pie, total));
            
            else if (genre == 1) //hommes
                printf("Hommes piétons : %.2f %%\n", pourcentage(l->d.pieton_h, total));
            
            else if (genre == 2) //femmes
                printf("Femmes piétonnes : %.2f %%\n", pourcentage(l->d.pieton_f, total));
            
            else if (genre == 3) //autres
                printf("Autres piétons : %.2f %%\n", pourcentage(l->d.pieton_a, total));
        }
    }

    //statistiques par genre
    else if (choix == 'g') {
        printf("\n--- Statistiques par genre ---\n");
        if (genre == 0 || genre == 1) {
            
            if (type == 0) //sans filtre sur le genre
                printf("Hommes : %.2f %%\n", pourcentage(total_h, total));
            
            else if (type == 1) //conducteurs
                printf("Hommes conducteurs : %.2f %%\n", pourcentage(l->d.conducteur_h, total));
            
            else if (type == 2) //passagers
                printf("Hommes passagers : %.2f %%\n", pourcentage(l->d.passager_h, total));
            
            else if (type == 3) //piétons
                printf("Hommes piétons : %.2f %%\n", pourcentage(l->d.pieton_h, total));
        }

        if (genre == 0 || genre == 2) {
            
            if (type == 0) //sans filtre sur le genre
                printf("Femmes : %.2f %%\n", pourcentage(total_f, total));
            
            else if (type == 1) //conducteurs
                printf("Femmes conductrices : %.2f %%\n", pourcentage(l->d.conducteur_f, total));
            
            else if (type == 2) //passagers
                printf("Femmes passagères : %.2f %%\n", pourcentage(l->d.passager_f, total));
            
            else if (type == 3) //piétons
                printf("Femmes piétonnes : %.2f %%\n", pourcentage(l->d.pieton_f, total));
        }

        if (genre == 0 || genre == 3) {
            
            if (type == 0) //sans filtre sur le genre
                printf("Autres : %.2f %%\n", pourcentage(total_a, total));
            
            else if (type == 1) //conducteurs
                printf("Autres conducteurs : %.2f %%\n", pourcentage(l->d.conducteur_a, total));
            
            else if (type == 2) //passagers
                printf("Autres passagers : %.2f %%\n", pourcentage(l->d.passager_a, total));
            
            else if (type == 3) //piétons
                printf("Autres piétons : %.2f %%\n", pourcentage(l->d.pieton_a, total));
        }
    }
    afficherListe(l->suivant, choix, genre, type);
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
	FILE *fichier = fopen("cy_crash_tech_small2_shuffled.txt", "r"); 
	
	if (fichier == NULL) { 
		printf ("Erreur d'ouverture de fichier .\n"); 
		return 0;
	}
	
	char ligne [512];
	fgets(ligne, sizeof(ligne),fichier);
	Stats lecture;
	
	Liste* liste = NULL;
	while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &lecture.annee, &lecture.id_collision, &lecture.id_vehicule, &lecture.localisation, &lecture.type, &lecture.gravite, &lecture.genre, &lecture.annee_naissance, &lecture.but_trajet) == 9) 
		liste = insertionListe(liste, lecture);
	
	char c, choix;
	int genre = 0, type = 0, parametre = 0;
	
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
	} while (parametre < 0 || parametre > 6);
	
	switch (parametre) {
	    case 1 : genre = 1 ; break;
	    case 2 : genre = 2 ; break;
	    case 3 : genre = 3 ; break;
	    case 4 : type = 1 ; break;
	    case 5 : type = 2 ; break;
	    case 6 : type = 3 ; break;
	}
	afficherListe(liste, choix, genre, type);
	fclose(fichier);
	libererListe(liste);
	return 1;
}
