#include "tas_min.h"

/*
 * Initialisation de la structure du Tas.
 * J'alloue le tableau de pointeurs dynamiquement.
 */
TasMin* creerTasMin(unsigned int capacite) {
    TasMin* tasMin = (TasMin*)malloc(sizeof(TasMin));
    tasMin->taille = 0;
    tasMin->capacite = capacite;
    tasMin->tableau = (NoeudHuffman**)malloc(capacite * sizeof(NoeudHuffman*));
    return tasMin;
}

// Libération propre pour éviter les fuites mémoire
void libererTasMin(TasMin* tasMin) {
    if (tasMin) {
        free(tasMin->tableau);
        free(tasMin);
    }
}

// Helper simple pour échanger deux pointeurs dans le tableau
void echangerNoeuds(NoeudHuffman** a, NoeudHuffman** b) {
    NoeudHuffman* temp = *a; *a = *b; *b = temp;
}

/*
 * FONCTION CLE DU TAS (Heapify)
 * Vérifie et corrige l'ordre du tas en descendant (Percolate Down).
 * Si un nœud est plus grand que ses enfants, on l'échange avec le plus petit des deux.
 */
void entasserMin(TasMin* tasMin, unsigned int idx) {
    unsigned int plusPetit = idx;
    unsigned int gauche = 2 * idx + 1;
    unsigned int droite = 2 * idx + 2;

    // Je compare avec le fils gauche...
    if (gauche < tasMin->taille && tasMin->tableau[gauche]->freq < tasMin->tableau[plusPetit]->freq)
        plusPetit = gauche;

    // ...puis avec le fils droit
    if (droite < tasMin->taille && tasMin->tableau[droite]->freq < tasMin->tableau[plusPetit]->freq)
        plusPetit = droite;

    // Si l'ordre n'est pas respecté, on échange et on continue récursivement plus bas
    if (plusPetit != idx) {
        echangerNoeuds(&tasMin->tableau[plusPetit], &tasMin->tableau[idx]);
        entasserMin(tasMin, plusPetit);
    }
}

// Juste pour savoir si on a fini l'algorithme de Huffman
int estTailleUn(TasMin* tasMin) { return (tasMin->taille == 1); }

/*
 * Récupère l'élément prioritaire (le minimum) et réorganise le tas.
 * Complexité : O(log n) grâce à la structure d'arbre.
 */
NoeudHuffman* extraireTasMin(TasMin* tasMin) {
    if (tasMin->taille == 0) return NULL;

    // 1. On sauvegarde la racine (le minimum)
    NoeudHuffman* temp = tasMin->tableau[0];

    // 2. On met le dernier élément à la place de la racine
    tasMin->tableau[0] = tasMin->tableau[tasMin->taille - 1];
    tasMin->taille--;

    // 3. On appelle entasserMin pour remettre de l'ordre
    if (tasMin->taille > 0) entasserMin(tasMin, 0);

    return temp;
}

/*
 * Ajoute un élément et le fait "remonter" à sa place (Percolate Up).
 */
void insererTasMin(TasMin* tasMin, NoeudHuffman* noeud) {
    tasMin->taille++;
    unsigned int i = tasMin->taille - 1;

    // Tant que le nœud est plus petit que son parent, on remonte
    while (i > 0 && noeud->freq < tasMin->tableau[(i - 1) / 2]->freq) {
        tasMin->tableau[i] = tasMin->tableau[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    tasMin->tableau[i] = noeud;
}

/*
 * Transforme un tableau en vrac en un tas valide.
 * On part du bas (hors feuilles) et on remonte.
 */
void construireTasMin(TasMin* tasMin) {
    int n = (int)tasMin->taille - 1;
    int i;
    for (i = (n - 1) / 2; i >= 0; i--) entasserMin(tasMin, i);
}

// Fonction "clé en main" pour créer le tas initial
TasMin* creerEtConstruireTasMin(char caracteres[], int frequences[], int taille) {
    TasMin* tasMin = creerTasMin(taille);
    int i;
    for (i = 0; i < taille; i++)
        tasMin->tableau[i] = nouveauNoeud(caracteres[i], frequences[i]);
    tasMin->taille = taille;
    construireTasMin(tasMin);
    return tasMin;
}
