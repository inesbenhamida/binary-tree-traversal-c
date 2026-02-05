#include <stdio.h>
#include <stdlib.h>
#include "DM1.h"

int main() {
    printf("\n===== Test: Création d'un arbre complet (h=3) =====\n");

    Arbre arbre = NULL;
    construit_complet(3, &arbre);

    Liste lst = NULL;

    // Test insere_niveau()
    printf("\n===== Test insere_niveau()=====\n");
    for (int i = 0; i <= 3; i++) {
        Liste temp = NULL;
        int retour = insere_niveau(arbre, i, &temp);
        printf("Niveau %d : Retour = %d\nContenu de la liste : ", i, retour);
        while (temp) {
            printf("%d ", temp->noeud->valeur);
            temp = temp->suivant;
        }
        printf("\n");
    }

    // Test parcours_largeur_naif
    printf("\n===== Test parcours_largeur_naif() =====\n");
    parcours_largeur_naif(arbre, &lst);
    printf("Résultat du parcours naïf : ");
    while (lst) {
        printf("%d ", lst->noeud->valeur);
        lst = lst->suivant;
    }
    printf("\n");

    // Test parcours_largeur
    printf("\n===== Test parcours_largeur() =====\n");
    lst = NULL;
    parcours_largeur(arbre, &lst);
    printf("Résultat du parcours optimisé : ");
    while (lst) {
        printf("%d ", lst->noeud->valeur);
        lst = lst->suivant;
    }
    printf("\n");

    // Test parcours_largeur_naif_V2 avec compteur
    printf("\n===== Test parcours_largeur_naif_V2() avec compteur =====\n");
    int nb_visite = 0;
    lst = NULL;
    parcours_largeur_naif_V2(arbre, &lst, &nb_visite);
    printf("Nombre de nœuds visités : %d\n", nb_visite);

    // Test parcours_largeur_V2 avec compteur
    printf("\n===== Test parcours_largeur_V2() optimisé avec compteur =====\n");
    nb_visite = 0;
    lst = NULL;
    parcours_largeur_V2(arbre, &lst, &nb_visite);
    printf("Nombre de nœuds visités : %d\n", nb_visite);

    // Test extrait_tete - Cas limites
    printf("\n===== Test extrait_tete() - Cas limites =====\n");

    Liste test_liste = NULL;
    Cellule *res = extrait_tete(&test_liste);
    printf("Extraction d'une liste vide : %s\n", res == NULL ? "OK (Retourne NULL)" : "ERREUR");

    test_liste = alloue_cellule(alloue_noeud(1, NULL, NULL));
    res = extrait_tete(&test_liste);
    printf("Extraction d'une liste avec 1 élément : %s\n", test_liste == NULL ? "OK (liste vide après extraction)" : "ERREUR");

    test_liste = alloue_cellule(alloue_noeud(2, NULL, NULL));
    test_liste->suivant = alloue_cellule(alloue_noeud(3, NULL, NULL));

    printf("Avant extraction : ");
    Liste tmp = test_liste;
    while (tmp) {
        printf("%d ", tmp->noeud->valeur);
        tmp = tmp->suivant;
    }
    printf("\n");

    res = extrait_tete(&test_liste);

    printf("Après extraction : ");
    tmp = test_liste;
    while (tmp) {
        printf("%d ", tmp->noeud->valeur);
        tmp = tmp->suivant;
    }
    printf("\n");

    return 0;
}
