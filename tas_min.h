#ifndef TAS_MIN_H
#define TAS_MIN_H
#include "huffman.h"

// Structure représentant ma file de priorité (Tas Min)
// C'est un tableau dynamique de pointeurs vers des nœuds Huffman
typedef struct TasMin {
    unsigned int taille;       // Nombre actuel d'éléments
    unsigned int capacite;     // Taille max allouée
    NoeudHuffman** tableau;    // Le tableau de données
} TasMin;

// Gestion du cycle de vie
TasMin* creerTasMin(unsigned int capacite);
void libererTasMin(TasMin* tasMin);

// Fonctions internes du tas
void echangerNoeuds(NoeudHuffman** a, NoeudHuffman** b);
void entasserMin(TasMin* tasMin, unsigned int idx);
int estTailleUn(TasMin* tasMin);

// Opérations principales (API)
NoeudHuffman* extraireTasMin(TasMin* tasMin);
void insererTasMin(TasMin* tasMin, NoeudHuffman* noeud);
void construireTasMin(TasMin* tasMin);
TasMin* creerEtConstruireTasMin(char caracteres[], int frequences[], int taille);

#endif
