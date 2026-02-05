#include <stdio.h>
#include <stdlib.h>
#include "DM1.h"

void insere_en_queue(Liste *lst, Cellule *nv_cell);

// Allouer une cellule avec un nœud donné

Cellule * alloue_cellule(Noeud * n) {
    Cellule *nv_cell = (Cellule *)malloc(sizeof(Cellule));
    if (nv_cell == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        return NULL;
    }
    nv_cell->noeud = n;
    nv_cell->suivant = NULL;
    return nv_cell;
}

//  Insérer une cellule en tête de liste
void insere_en_tete(Liste * liste, Cellule * nv_cell) {
    if (nv_cell == NULL) return;
    nv_cell->suivant = *liste;
    *liste = nv_cell;
}

void insere_en_queue(Liste *lst, Cellule *nv_cell) {
    if (*lst == NULL) {
        *lst = nv_cell;
    } else {
        Cellule *temp = *lst;
        while (temp->suivant) {
            temp = temp->suivant;
        }
        temp->suivant = nv_cell;
    }
}

// Extraire la première cellule de la liste
Cellule * extrait_tete(Liste * liste) {
    if (liste == NULL || *liste == NULL) {  
        return NULL;  
    }

    Cellule *cell_extraite = *liste;
    *liste = cell_extraite->suivant;
    cell_extraite->suivant = NULL;  

    return cell_extraite;
}



// Afficher la liste en ordre inverse
void affiche_liste_renversee(Liste liste) {
    if (liste == NULL) return;
    affiche_liste_renversee(liste->suivant);
    printf("%d ", liste->noeud->valeur);
}



// Initialisation d'une file vide
File initialisation() {
    File nouvelle_file = (File)malloc(sizeof(Queue));
    if (nouvelle_file == NULL) {
        printf("Erreur d'allocation mémoire pour la file.\n");
        return NULL;
    }
    nouvelle_file->debut = NULL;
    nouvelle_file->fin = NULL;
    nouvelle_file->taille = 0;
    return nouvelle_file;
}

// Vérifier si la file est vide
int est_vide(File f) {
    return (f->taille == 0);
}

// Ajouter un nœud à la file (enfiler)
int enfiler(File f, Noeud * n) {
    if (f == NULL) return 0;

    Cellule *nv_cell = alloue_cellule(n);
    if (nv_cell == NULL) return 0;

    if (est_vide(f)) {
        f->debut = nv_cell;
        f->fin = nv_cell;
    } else {
        f->fin->suivant = nv_cell;
        f->fin = nv_cell;
    }
    f->taille++;
    return 1;
}

// Retirer un nœud de la file (défiler)
int defiler(File f, Noeud **sortant) {
    if (f == NULL || est_vide(f)) return 0;

    Cellule *cell_extraite = f->debut;
    *sortant = cell_extraite->noeud;

    f->debut = f->debut->suivant;
    if (f->debut == NULL) f->fin = NULL;

    free(cell_extraite);
    f->taille--;
    return 1;
}


// Allouer un nœud avec une valeur et des enfants gauche/droite
Noeud * alloue_noeud(int val, Arbre fg, Arbre fd) {
    Noeud *nv_noeud = (Noeud *)malloc(sizeof(Noeud));
    if (nv_noeud == NULL) {
        printf("Erreur d'allocation mémoire pour le nœud.\n");
        return NULL;
    }
    nv_noeud->valeur = val;
    nv_noeud->fg = fg;
    nv_noeud->fd = fd;
    return nv_noeud;
}

// Construire un arbre binaire complet de hauteur h
int construit_complet(int h, Arbre * a) {
    if (h < 0) return 0;

    int total_noeuds = (1 << (h + 1)) - 1; // 2^(h+1) - 1
    Noeud **file = (Noeud **)malloc(total_noeuds * sizeof(Noeud *));
    if (file == NULL) return 0;

    *a = alloue_noeud(1, NULL, NULL);
    if (*a == NULL) {
        free(file);
        return 0;
    }

    file[0] = *a;
    int index = 0;
    for (int i = 1; i < total_noeuds; i += 2) {
        Noeud *parent = file[index++];
        Noeud *fg = alloue_noeud(i + 1, NULL, NULL);
        Noeud *fd = alloue_noeud(i + 2, NULL, NULL);
        if (!fg || !fd) {
            free(file);
            return 0;
        }
        parent->fg = fg;
        parent->fd = fd;
        file[i] = fg;
        file[i + 1] = fd;
    }

    free(file);
    return 1;
}

// Construire un arbre filiforme aléatoire de hauteur h
int construit_filiforme_aleatoire(int h, Arbre * a, int graine) {
    if (h < 0) return 0;
    srand(graine);
    *a = alloue_noeud(1, NULL, NULL);
    if (*a == NULL) return 0;

    Noeud *courant = *a;
    for (int i = 2; i <= h + 1; i++) {
        if (rand() % 2 == 0) {
            courant->fg = alloue_noeud(i, NULL, NULL);
            courant = courant->fg;
        } else {
            courant->fd = alloue_noeud(i, NULL, NULL);
            courant = courant->fd;
        }
    }
    return 1;
}


int insere_niveau(Arbre a, int niv, Liste * lst) {
    if (a == NULL) return 0; 
    
    if (niv == 0) {
        Cellule *nv_cell = alloue_cellule(a);
        if (nv_cell == NULL) return 0;
        insere_en_queue(lst, nv_cell); // Insère en queue au lieu d’en tête
        return 1;
    }

    int gauche = insere_niveau(a->fg, niv - 1, lst);
    int droite = insere_niveau(a->fd, niv - 1, lst);
    
    return (gauche || droite) ? 1 : 0; 
}



int parcours_largeur_naif(Arbre a, Liste * lst) {
    if (a == NULL) return 0;

    int h = 0;
    Liste temp = NULL;
    printf("Début du parcours naïf\n");

    while (insere_niveau(a, h, &temp)) {
        printf("Niveau %d ajouté\n", h);

        // Vérification du contenu de temp avant d'extraire
        if (temp == NULL) {
            printf("Erreur : temp est NULL, boucle infinie \n");
            break;
        }

        while (temp) {
            Cellule *c = extrait_tete(&temp);
            if (c) {
                printf("Ajout du nœud %d à la liste principale\n", c->noeud->valeur);
                insere_en_tete(lst, c);
            }
        }

        h++;
        if (h > 100) { 
            printf("Erreur : Trop de niveaux parcourus, arrêt forcé\n");
            break;
        }
    }

    printf("Fin du parcours naïf\n");
    return 1;
}


// Parcours en largeur optimisé avec file (queue)
int parcours_largeur(Arbre a, Liste * lst) {
    if (a == NULL) return 1;

    File f = initialisation();
    if (!f) return 0;

    if (!enfiler(f, a)) {
        free(f);
        return 0;
    }

    while (!est_vide(f)) {
        Noeud *courant;
        if (!defiler(f, &courant)) break;

        Cellule *nv_cell = alloue_cellule(courant);
        if (!nv_cell) {
            free(f);
            return 0;
        }
        insere_en_tete(lst, nv_cell);

        if (courant->fg) enfiler(f, courant->fg);
        if (courant->fd) enfiler(f, courant->fd);
    }

    free(f);
    return 1;
}



//Parcours largeur naïf avec compteur
int parcours_largeur_naif_V2(Arbre a, Liste * lst, int * nb_visite) {
    if (a == NULL) return 1;

    int h = 0;
    Liste temp = NULL;
    *nb_visite = 0;
    printf("Début du parcours naïf V2\n");

    while (insere_niveau(a, h, &temp)) {
        printf("Niveau %d ajouté\n", h);

        while (temp) {
            Cellule *c = extrait_tete(&temp);
            if (c) {
                printf("Ajout du nœud %d à la liste principale\n", c->noeud->valeur);
                insere_en_tete(lst, c);
                (*nb_visite)++; 
            }
        }
        h++;
    }

    printf("Fin du parcours naïf V2\n");
    return 1;
}

// Parcours largeur optimisé avec compteur
int parcours_largeur_V2(Arbre a, Liste * lst, int * nb_visite) {
    if (a == NULL) return 1;

    File f = initialisation();
    if (!f) return 0;

    *nb_visite = 0;
    printf("Début du parcours largeur optimisé V2\n");

    if (!enfiler(f, a)) {
        free(f);
        return 0;
    }

    while (!est_vide(f)) {
        Noeud *courant;
        if (!defiler(f, &courant)) break;

        Cellule *nv_cell = alloue_cellule(courant);
        if (!nv_cell) {
            free(f);
            return 0;
        }

        insere_en_tete(lst, nv_cell);
        (*nb_visite)++; 

        if (courant->fg) enfiler(f, courant->fg);
        if (courant->fd) enfiler(f, courant->fd);
        printf("Fin du parcours largeur optimisé V2 | Total nœuds visités : %d\n", *nb_visite);

    }

    free(f);
    printf("Fin du parcours largeur optimisé V2\n");
    return 1;
}
