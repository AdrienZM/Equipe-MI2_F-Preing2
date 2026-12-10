#include "Fonctions.h"

int afficherMenu() {
    int choix = -1;
	printf("Souhaitez - vous essayer un autre mode ? \n Oui : 1 ; Non : 0\n");
	while (choix < 0 || choix > 1) {
        if ((scanf("%d", &choix) != 1) || choix < 0 || choix > 1) {
        	printf("Mauvaise saisie.\n");
            choix = -1;
        }
        viderBuffer();
    }
    if (choix == 1) {
    	do {
		    printf("\033[2J\033[H");

		    printf("=============================\n");
		    printf("         Crash Tech          \n");
		    printf("=============================\n\n");

		    printf("1. Mode Year Data\n");
		    printf("2. Mode Age Data\n");
		    printf("3. Mode Crash Data\n");
		    printf("0. Quitter\n\n");

		    printf("Votre choix : ");

		    if (scanf("%d", &choix) != 1) {
		        printf("\nMauvaise saisie.\n");
		        choix = -1;
		    }
		    viderBuffer();
    	} while (choix < 0 || choix > 3);
    }
    return choix;
}

int choixAnnee() {
	int nb = 0, secu = 0;
	for(int j = 0 ; j < 3 ; j++) {
		for(int i = 0 ; i < 41 ; i++) {
			if (j == 0) {
				if (i == 0)
					printf("\n┏");
				else if (i == 40)
					printf("┓\n");
				else if (i % 2 == 1)
					printf("━━━━");
				else if (i % 2 == 0)
					printf("┳");
			}
				
			else if (j == 2) {
				if (i == 0)
					printf("\n┗");
				else if (i == 40)
					printf("┛\n");
				else if (i % 2 == 1)
					printf("━━━━");
				else if (i % 2 == 0)
					printf("┻");
			}
				
			else if (j == 1) {
				if (i % 2 == 0)
					printf("┃");
				else
					printf("%d", 2005+(i/2));
			}
		}
	}
	
	printf("\n Entrez l'année (2005 - 2024) dont vous souhaitez consulter les statistiques : ");
	do {
		if ((scanf("%d", &nb) != 1) || nb < 2005 || nb > 2024) {
			secu = 1; //force la condition de rentrer de la boucle while
			printf("Une erreur c'est produite, vérifiez bien que la valeur entrée est une année comprise entre 2005 et 2024 inclu.\n Veulliez recommencer : ");
		}
			
		else 
			secu = 0;
		viderBuffer();
	} while (secu == 1);
	return nb;
	
}

char menuTab() {
	char var;
	int secu = 0;
	printf("Souhaitez vous consulter les statistiques d'une année ? Oui : o ; Non : n\n");
	do{
		if ((scanf(" %c", &var) != 1) || (var != 'o' && var != 'n')) {
			secu = 1;
			printf("Une erreur c'est produite, vérifiez bien que la valeur entrée est une année comprise entre 2005 et 2024 inclu.\n Veulliez recommencer : ");
		}
			
		else {
			if (var >= 'A' && var <= 'Z')
				var += 'a' - 'A';
			secu = 0;
		}
		
		viderBuffer();
	} while (secu == 1);
	return var;		
}

void afficheTabStats(int tab[20][5], int an) {
	printf("\n En %d, il y a eu %d accident(s), qui ont tué %d personne(s), %d ont été blessé gravement, %d légerment, et %d sont indemne.\n\n", 
		an+2005, tab[an][0], tab[an][2],tab[an][3], tab[an][4], tab[an][1]);
}

void graphique(float total, float valeur) {
	int a = 100 * valeur / total;
	for (int i = 0 ; i < 100 ; i++) {
		if (i < a)
			printf("\u25A0");
		else
			printf(" ");
	}
	printf("|\n");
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
        
            if (genre == 0) { //sans filtre sur le type
                printf("\033[31m Conducteurs : %06.2f %%         |", pourcentage(total_cond, total));
                graphique(total, total_cond);
            	printf("\033[0m");
            }
            
            else if (genre == 1) { //hommes
                printf("\033[31m Hommes conducteurs : %06.2f %%  |", pourcentage(l->d.conducteur_h, total_h));
                graphique(total_h, l->d.conducteur_h);
            	printf("\033[0m");
            }
            
            else if (genre == 2) { //femmes
                printf("\033[31m Femmes conductrices : %06.2f %% |", pourcentage(l->d.conducteur_f, total_f));
                graphique(total_f, l->d.conducteur_f);
            	printf("\033[0m");
            }
            
            else if (genre == 3) { //autres
                printf("\033[31m Autres conducteurs : %06.2f %%  |", pourcentage(l->d.conducteur_a, total_a));
                graphique(total_a, l->d.conducteur_a);
            	printf("\033[0m");
            }
        }

        if (type == 0 || type == 2) { //0 : tous ; 2 : passagers
        
            if (genre == 0) { //sans filtre sur le type
                printf("\033[33m Passagers : %06.2f %%           |", pourcentage(total_pas, total));
                graphique(total, total_pas);
            	printf("\033[0m");
            }
                
            else if (genre == 1) { //hommes
                printf("\033[33m Hommes passagers : %06.2f %%    |", pourcentage(l->d.passager_h, total_h));
                graphique(total_h, l->d.passager_h);
            	printf("\033[0m");
            }
            
            else if (genre == 2) { //femmes
                printf("\033[33m Femmes passagères : %06.2f %%   |", pourcentage(l->d.passager_f, total_f));
           	 graphique(total_f, l->d.passager_f);
            	printf("\033[0m");
            }
            
            else if (genre == 3) { //autres
                printf("\033[33m Autres passagers : %06.2f %%    |", pourcentage(l->d.passager_a, total_a));
                graphique(total_a, l->d.passager_a);
            	printf("\033[0m");
            }
        }

        if (type == 0 || type == 3) { //0 : tous ; 3 : piétons
        
            if (genre == 0) { //sans filtre sur le type
                printf("\033[32m Piétons : %06.2f %%             |", pourcentage(total_pie, total));
                graphique(total, total_pie);
            	printf("\033[0m");
            }
            
            else if (genre == 1) { //hommes
                printf("\033[32m Hommes piétons : %06.2f %%      |", pourcentage(l->d.pieton_h, total_h));
                graphique(total_h, l->d.pieton_h);
            	printf("\033[0m");
            }
            
            else if (genre == 2) { //femmes
                printf("\033[32m Femmes piétonnes : %06.2f %%    |", pourcentage(l->d.pieton_f, total_f));
                graphique(total_f, l->d.pieton_f);
            	printf("\033[0m");
            }
            
            else if (genre == 3) { //autres
                printf("\033[32m Autres piétons : %06.2f %%      |", pourcentage(l->d.pieton_a, total_a));
                graphique(total_a, l->d.pieton_a);
            	printf("\033[0m");
            }
        }
    }



    //statistiques par genre
    else if (choix == 'g') {
        printf("\n--- Statistiques par genre ---\n");
        if (genre == 0 || genre == 1) {
            
            if (type == 0) { //sans filtre sur le genre
            	printf("\033[94m Hommes : %06.2f %%              |", pourcentage(total_h, total));
            	graphique(total, total_h);
            	printf("\033[0m");
            }
            
            else if (type == 1) { //conducteurs
                printf("\033[94m Hommes conducteurs : %06.2f %%  |", pourcentage(l->d.conducteur_h, total_cond));
                graphique(total_cond, l->d.conducteur_h);
            	printf("\033[0m");
            }
            
            else if (type == 2) { //passagers
                printf("\033[94m Hommes passagers : %06.2f %%    |", pourcentage(l->d.passager_h, total_pas));
                graphique(total_pas, l->d.passager_h);
            	printf("\033[0m");
            }
            
            else if (type == 3) { //piétons
                printf("\033[94m Hommes piétons : %06.2f %%      |", pourcentage(l->d.pieton_h, total_pie));
                graphique(total_pie, l->d.pieton_h);              
            	printf("\033[0m");
            }
        }

        if (genre == 0 || genre == 2) {
            
            if (type == 0) {//sans filtre sur le genre
                printf("\033[95m Femmes : %06.2f %%              |", pourcentage(total_f, total));
                graphique(total, total_f);
            	printf("\033[0m");
            }
            
            else if (type == 1) { //conducteurs
                printf("\033[95m Femmes conductrices : %06.2f %% |", pourcentage(l->d.conducteur_f, total_cond));
                graphique(total_cond, l->d.conducteur_f);
            	printf("\033[0m");
            }
            
            else if (type == 2) { //passagers
                printf("\033[95m Femmes passagères : %06.2f %%   |", pourcentage(l->d.passager_f, total_pas));
                graphique(total_pas, l->d.passager_f);
            	printf("\033[0m");
            }
            
            else if (type == 3) { //piétons
                printf("\033[95m Femmes piétonnes : %06.2f %%    |", pourcentage(l->d.pieton_f, total_pie));
                graphique(total_pie, l->d.pieton_f);
            	printf("\033[0m");
            }
        }

        if (genre == 0 || genre == 3) {
            
            if (type == 0) { //sans filtre sur le genre
                printf("\033[37m Autres : %06.2f %%              |", pourcentage(total_a, total));
                graphique(total, total_a);
            	printf("\033[0m");
            }
            
            else if (type == 1) { //conducteurs
                printf("\033[37m Autres conducteurs : %06.2f %%  |", pourcentage(l->d.conducteur_a, total_cond));
                graphique(total_cond, l->d.conducteur_a);
            	printf("\033[0m");
            }
            
            else if (type == 2) { //passagers
                printf("\033[37m Autres passagers : %06.2f %%    |", pourcentage(l->d.passager_a, total_pas));
                graphique(total_pas, l->d.passager_a);
            	printf("\033[0m");
            }
            
            else if (type == 3) { //piétons
                printf("\033[37m Autres piétons : %06.2f %%      |", pourcentage(l->d.pieton_a, total_pie));
                graphique(total_pie, l->d.pieton_a);
            	printf("\033[0m");
            }
        }
    }
    afficherListe(l->suivant, choix, genre, type);
}

void affichageAVL(AVL* a, int annee_saisie, int id_saisie) {
	/*Fonction qui permet d'afficher un tableau contenant tous les véhicules liés à l'accident recherché ainsi que le but de leur trajet et chaque victime liée à chaque véhicule, leur rôle, genre, la gravité de leurs blessures et leur âge*/
	
	//Recherche du bon noeud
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
		if (tmp == NULL) {
   			printf("Aucun véhicule associé à cet accident.\n");
			return;
		}
		Victime* t = tmp->victimes;
		int i = 1, j = 1;
		printf("=== Collision %d (Annee %d) ===\n", a->id_collision, a->annee);
		
		while (tmp != NULL) {
			j = 1;
			t = tmp->victimes;
			
			printf("\u250C\u2500  Véhicule %d ", i); //début du tableau
			for(int i = 0 ; i < 55 ; i++)
				printf("\u2500");
			printf("\u2510\n"); //fin de la ligne véhicule
			
			printf("\u2502 But du Trajet : ");
			switch (tmp->but_trajet) {
					case -1 : 
						printf("Non renseigné                                       \u2502\n");
						break;
					case 0 : 
						printf("Non renseigné                                       \u2502\n");
						break;
					case 1 : 
						printf("Domicile – travail                                  \u2502\n");
						break;
					case 2 : 
						printf("Domicile – école                                    \u2502\n");
						break;
					case 3 : 
						printf("Courses                                             \u2502\n");
						break;
					case 4 : 
						printf("Déplacement professionnel                           \u2502\n");
						break;
					case 5 : 
						printf("Loisirs                                             \u2502\n");
						break;
					default : 
						printf("Autres                                              \u2502\n");
						break;
				}
				
				printf("\u251C");
				for(int i = 0 ; i < 69 ; i++){
					if (i == 13 || i == 28 || i == 40 || i == 58)
						printf("\u252C");
					else
						printf("\u2500");
				}
				printf("\u2524\n"); //fin de la ligne sous but trajet
				
				printf("\u2502   Victime   \u2502     Rôle     \u2502   Genre   \u2502     Gravité     \u2502    Âge   \u2502\n");
				
				printf("\u251C");
				for(int i = 0 ; i < 69 ; i++){
					if (i == 13 || i == 28 || i == 40 || i == 58)
						printf("\u253C");
					else
						printf("\u2500");
				}
				printf("\u2524\n"); //fin de la ligne sous les types
				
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
				
				if (t->age <= 1)
					printf("  %2d an   \u2502\n", t->age);
				else
					printf("  %2d ans  \u2502\n", t->age); 
				t = t->next; //fin de la ligne pour la victime #j
				j++;
			}
			i++;
			
			printf("\u2514");
			for(int i = 0 ; i < 69 ; i++){
				if (i == 13 || i == 28 || i == 40 || i == 58)
					printf("\u2534");
				else
					printf("\u2500");
			}
			printf("\u2518\n");// fin du tableau
			tmp = tmp->next;
		}
	}
	return;
}
