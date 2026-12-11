# Equipe-MI2_F-Preing2
Ce projet permet de faire des statistiques sur les accidents de la route de 2005 à 2024 inclus en France. 
Le projet comporte 3 modes : 

* **Année** : le programme fait des statistiques en fonction des années sur le nombre de victimes indemnes, blessés légèrement/ gravement et mortes. Ces statistiques sont faites dans un tableau statique.

* **Age** : le programme fait des statistiques en fonction de l'âge des victimes. Il donne ensuite les statistiques en fonction du genre où du type de personnes (conducteur, passager, piéton) avec la possibilité d'ajouter un filtre. Ces statistiques sont faites dans une liste chainée.

* **Accident** : le programme donne toutes les informations liés à un accident identifié par l'année où il a eu lieu ainsi que son id (le ième accident renseigné). Afin de permettre une recherche rapide, les accidents sont placés dans un AVL où chaque noeud contient une liste chainée des véhicules liés à l'accident. Chaque véhicule contient à son tour une liste chainée des victimes liées à celui-ci.

**Installation et Compilation**

### Prérequis
* Un compilateur C (`gcc`).
* L'outil `make` (optionnel mais recommandé).

### Préparation : 
Télécharger le fichier zip puis l'extraire. Mettre le fichier de données dans le dossier *Equipe-MI2_F-Preing2-main*. **Pas besoin de déplacer les fichiers .c et .h de leur dossier.**

### Compilation
Utilisez le **Makefile** fourni pour compiler le projet simplement :
```bash
make
```
ou
```bash
make all
```
Pour lancer le programme
```bash
./Crash_Tech_exe Mode de Lancement Fichier CSV
```
**Modes** : Données_Année | Données_Age | Données_Accident

**Autres commandes**

Nettoyer les fichiers objets : 
```bash
make clean
```
Nettoyage total (Objets, Executable) : 
```bash
make fclean
```
Recompillage : 
```bash
make re
