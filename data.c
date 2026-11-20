#include <stdio.h>
#include "Structures.h"
#include "Fonctions.h"

// Enleve les espaces au debut et a la fin d'un texte 
void supprimer_espaces_inutiles(char texte[]) {
    int indice_debut = 0;

    // On avance jusqu'au premier caractere qui n'est pas un espace 
    while (texte[indice_debut] == ' ' || texte[indice_debut] == '\t') {
        indice_debut++;
    }

    // On decale tous les caracteres vers le debut du texte 
    int indice_ecriture = 0;
    while (texte[indice_debut + indice_ecriture] != '\0') {
        texte[indice_ecriture] = texte[indice_debut + indice_ecriture];
        indice_ecriture++;
    }
    texte[indice_ecriture] = '\0';

    // On supprime les espaces qui restent a la fin du texte 
    int indice_fin = indice_ecriture - 1;
    while (indice_fin >= 0 && (texte[indice_fin] == ' ' || texte[indice_fin] == '\t')) {
        texte[indice_fin] = '\0';
        indice_fin--;
    }
}

// Decoupe une ligne brute sur les points-virgules ';' et range les 9 textes dans tableau_colonnes 
// Retourne 1 si la ligne contient exactement 9 colonnes, 0 sinon 
int decouper_ligne_en_colonnes(char ligne_brute[], char tableau_colonnes[NOMBRE_COLONNES_FICHIER][TAILLE_MAX_COLONNE]) {
    int numero_colonne = 0;
    int position_dans_colonne = 0;
    int position_dans_ligne = 0;

    while (ligne_brute[position_dans_ligne] != '\0' &&
           ligne_brute[position_dans_ligne] != '\n' &&
           ligne_brute[position_dans_ligne] != '\r') {

        if (ligne_brute[position_dans_ligne] == ';') {
          
            // On ferme le texte de la colonne actuelle et on passe a la suivante 
            tableau_colonnes[numero_colonne][position_dans_colonne] = '\0';
            numero_colonne++;

            if (numero_colonne >= NOMBRE_COLONNES_FICHIER) {
                return 0; /* Trop de points-virgules sur la ligne */
            }
            position_dans_colonne = 0;
        } else {
            // On copie le caractere dans la colonne actuelle sans depasser sa taille maximale 
            if (position_dans_colonne < TAILLE_MAX_COLONNE - 1) {
                tableau_colonnes[numero_colonne][position_dans_colonne] = ligne_brute[position_dans_ligne];
                position_dans_colonne++;
            }
        }

        position_dans_ligne++;
    }

    // On ferme le texte de la derniere colonne 
    tableau_colonnes[numero_colonne][position_dans_colonne] = '\0';

    // Pour 9 colonnes (de 0 a 8), on doit avoir atteint le numero 8 
    if (numero_colonne != NOMBRE_COLONNES_FICHIER - 1) {
        return 0;
    }

    return 1;
}

// Transforme un texte en nombre entier 
int convertir_texte_en_entier(char texte[], int valeur_par_defaut) {
    if (texte[0] == '\0') {
        return valeur_par_defaut;
    }

    int position = 0;
    int signe = 1;
    int resultat = 0;

    // Gestion du signe moins si le nombre est negatif 
    if (texte[0] == '-') {
        signe = -1;
        position = 1;
        if (texte[1] == '\0') {
            return valeur_par_defaut;
        }
    }

    // On lit chaque caractere et on construit le nombre chiffre par chiffre 
    while (texte[position] != '\0') {
        if (texte[position] < '0' || texte[position] > '9') {
            return valeur_par_defaut;
        }
        int chiffre = texte[position] - '0';
        resultat = resultat * 10 + chiffre;
        position++;
    }

    return resultat * signe;
}

// Transforme un texte en tres grand nombre entier (pour le numero d'accident) sans utiliser atoll 
long long convertir_texte_en_grand_entier(char texte[], long long valeur_par_defaut) {
    if (texte[0] == '\0') {
        return valeur_par_defaut;
    }

    int position = 0;
    long long resultat = 0;

    while (texte[position] != '\0') {
        if (texte[position] < '0' || texte[position] > '9') {
            return valeur_par_defaut;
        }
        int chiffre = texte[position] - '0';
        resultat = resultat * 10 + chiffre;
        position++;
    }

    return resultat;
}

// Copie un texte dans un autre sans depasser la taille maximale 
void copier_texte_securise(char destination[], char source[], int taille_maximale) {
    int position = 0;
    while (source[position] != '\0' && position < taille_maximale - 1) {
        destination[position] = source[position];
        position++;
    }
    destination[position] = '\0';
}

// Ouvre le fichier de donnees et saute la premiere ligne qui contient les titres des colonnes 
FILE *ouvrir_fichier_donnees(char *chemin_fichier) {
    FILE *fichier_donnees = fopen(chemin_fichier, "r");
    if (fichier_donnees == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s'.\n", chemin_fichier);
        return NULL;
    }

    // On lit et on ignore la premiere ligne d'en-tete (year;collision_id;...) 
    char ligne_entete[TAILLE_MAX_LIGNE_FICHIER];
    if (fgets(ligne_entete, TAILLE_MAX_LIGNE_FICHIER, fichier_donnees) == NULL) {
        printf("Erreur : le fichier '%s' est vide.\n", chemin_fichier);
        fclose(fichier_donnees);
        return NULL;
    }

    return fichier_donnees;
}

// Lit la prochaine ligne valide du fichier et remplit la structure donnees_victime 
// Retourne 1 si une victime a ete lue, 0 si on a atteint la fin du fichier 
int lire_ligne_suivante(FILE *fichier_donnees, DonneesLigneFichier *donnees_victime) {
    char ligne_brute[TAILLE_MAX_LIGNE_FICHIER];
    char tableau_colonnes[NOMBRE_COLONNES_FICHIER][TAILLE_MAX_COLONNE];

    while (fgets(ligne_brute, TAILLE_MAX_LIGNE_FICHIER, fichier_donnees) != NULL) {
        // Etape 1 : on decoupe la ligne en 9 textes. Si la ligne est cassee, on passe a la suivante 
        int ligne_est_valide = decouper_ligne_en_colonnes(ligne_brute, tableau_colonnes);
        if (ligne_est_valide == 0) {
            continue;
        }

        // Etape 2 : on enleve les espaces en trop dans chacune des 9 colonnes 
        for (int indice_colonne = 0; indice_colonne < NOMBRE_COLONNES_FICHIER; indice_colonne++) {
            supprimer_espaces_inutiles(tableau_colonnes[indice_colonne]);
        }

        // Etape 3 : on convertit chaque colonne texte et on la range dans la structure 
        donnees_victime->annee                = (short)convertir_texte_en_entier(tableau_colonnes[0], 0);
        donnees_victime->identifiant_accident = convertir_texte_en_grand_entier(tableau_colonnes[1], 0);
        copier_texte_securise(donnees_victime->identifiant_vehicule, tableau_colonnes[2], TAILLE_MAX_IDENTIFIANT_VEHICULE);
        donnees_victime->emplacement_victime  = (signed char)convertir_texte_en_entier(tableau_colonnes[3], -1);
        donnees_victime->type_usager          = (signed char)convertir_texte_en_entier(tableau_colonnes[4], -1);
        donnees_victime->gravite_blessure     = (signed char)convertir_texte_en_entier(tableau_colonnes[5], -1);
        donnees_victime->genre_victime        = (signed char)convertir_texte_en_entier(tableau_colonnes[6], -1);
        donnees_victime->annee_naissance      = (short)convertir_texte_en_entier(tableau_colonnes[7], -1);
        donnees_victime->motif_trajet         = (signed char)convertir_texte_en_entier(tableau_colonnes[8], -1);

        return 1;
    }

    return 0; // Plus aucune ligne a lire : fin du fichier 
}
