#include <stdio.h>
#include "Structures.h"
#include "Fonctions.h"

// Ouvre le fichier CSV et passe la premiere ligne qui contient les titres des colonnes
FILE *ouvrir_fichier_donnees(char *chemin_fichier) {
    FILE *fichier_donnees = fopen(chemin_fichier, "r");
    if (fichier_donnees == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s'.\n", chemin_fichier);
        return NULL;
    }

    // On lit caractere par caractere jusqu'a la fin de la premiere ligne d'en-tete
    int caractere = fgetc(fichier_donnees);
    if (caractere == EOF) {
        printf("Erreur : le fichier '%s' est vide.\n", chemin_fichier);
        fclose(fichier_donnees);
        return NULL;
    }
    while (caractere != '\n' && caractere != EOF) {
        caractere = fgetc(fichier_donnees);
    }

    return fichier_donnees;
}

// Lit la ligne suivante du fichier (9 entiers separes par ';')
// Retourne 1 si une ligne a ete lue, 0 si on est a la fin du fichier
int lire_ligne_suivante(FILE *fichier_donnees, DonneesLigneFichier *donnees_victime) {
    int annee;
    int identifiant_accident;
    int identifiant_vehicule;
    int emplacement_victime;
    int type_usager;
    int gravite_blessure;
    int genre_victime;
    int annee_naissance;
    int motif_trajet;

    // %d lit un entier decimal (et ignore automatiquement les zeros devant comme 00000001)
    int nombre_valeurs_lues = fscanf(fichier_donnees, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                                     &annee,
                                     &identifiant_accident,
                                     &identifiant_vehicule,
                                     &emplacement_victime,
                                     &type_usager,
                                     &gravite_blessure,
                                     &genre_victime,
                                     &annee_naissance,
                                     &motif_trajet);

    if (nombre_valeurs_lues == 9) {
        donnees_victime->annee                = (short)annee;
        donnees_victime->id_accident = identifiant_accident;
        donnees_victime->id_vehicule = (short)identifiant_vehicule;
        donnees_victime->position  = (signed char)emplacement_victime;
        donnees_victime->type         = (signed char)type_usager;
        donnees_victime->gravite   = (signed char)gravite_blessure;
        donnees_victime->genre      = (signed char)genre_victime;
        donnees_victime->annee_naissance      = (short)annee_naissance;
        donnees_victime->trajet         = (signed char)motif_trajet;
        return 1;
    }

    return 0; // Fin du fichier
}

// Combine annee et identifiant_accident pour faire la cle de l'AVL (ex: 200500000001)
long long creer_cle_accident(short annee, int identifiant_accident) {
    return (long long)annee * 100000000LL + (long long)identifiant_accident;
}
  

    
