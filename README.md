## Algorithmique : Parcours d'Arbres Binaires en C

Ce projet consiste en l'implémentation et l'analyse comparative de plusieurs méthodes de parcours en largeur d'un arbre binaire. 
L'objectif est d'étudier l'efficacité des algorithmes selon les structures de données utilisées.
## 👤 Auteure 
Inès Benhamida
## Analyse et Performances
Le projet compare deux approches pour le parcours en largeur :
Méthode Naïve : Exploration niveau par niveau avec une complexité de $O(n^2)$ sur un arbre complet. 
Méthode Optimisée : Utilisation d'une file FIFO pour garantir que chaque nœud n'est visité qu'une seule fois, ramenant la complexité à $O(n)$.

##  Fonctionnalités TechniquesGestion des structures : 
Implémentation complète de listes chaînées et de files (enfiler, défiler).
Génération d'arbres : Fonctions pour construire des arbres binaires complets ou des arbres filiformes aléatoires.
Analyse de complexité : Étude théorique des performances basée sur la forme de l'arbre (complet vs filiforme).
## 💻 Compilation et Tests
Le projet a été testé localement pour valider la construction des arbres et l'ordre des parcours.

Pour compiler et lancer les tests :
gcc -Wall main.c dm1.c -o parcours_arbres
./parcours_arbres
