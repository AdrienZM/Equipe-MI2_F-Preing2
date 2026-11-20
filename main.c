#include <stdio.h>
#include <string.h>
#include "Structures.h"
#include "Fonctions.h"

// Affiche comment lancer le programme en cas d'erreur
void afficher_mode_emploi(char *nom_programme) {
    printf("Utilisation : %s <MODE> <fichier.csv>\n", nom_programme);
    printf("Modes possibles :\n");
    printf("  YEAR_DATA  : statistiques par annee (2005 a 2024)\n");
    printf("  AGE_DATA   : statistiques par age\n");
    printf("  CRASH_DATA : recherche detaillee d'un accident\n");
}

int main(int nombre_arguments, char *tableau_arguments[]) {
    // 1. Verification qu'il y a bien 2 arguments apres le nom du programme
    if (nombre_arguments != 3) {
        printf("Erreur : il faut exactement 2 arguments (le mode et le fichier).\n");
        afficher_mode_emploi(tableau_arguments[0]);
        return 1;
    }

    char *mode_traitement = tableau_arguments[1];
    char *chemin_fichier  = tableau_arguments[2];

    // 2. Ouverture du fichier CSV avec la fonction de data.c
    FILE *fichier_donnees = ouvrir_fichier_donnees(chemin_fichier);
    if (fichier_donnees == NULL) {
        return 1;
    }

    // 3. Lancement du mode demande par l'utilisateur
    if (strcmp(mode_traitement, "YEAR_DATA") == 0) {
        printf("Mode YEAR_DATA lance avec le fichier '%s'.\n", chemin_fichier);
        // Plus tard : appeler ici la fonction de FonctionTab.c
    }
    else if (strcmp(mode_traitement, "AGE_DATA") == 0) {
        printf("Mode AGE_DATA lance avec le fichier '%s'.\n", chemin_fichier);
        // Plus tard : appeler ici la fonction du mode AGE_DATA
    }
    else if (strcmp(mode_traitement, "CRASH_DATA") == 0) {
        printf("Mode
