#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "couleurs.h"

#define MAX_TREE_HT 256     // Profondeur max théorique
#define MAX_ALPHABET 256    // Support ASCII étendu

// Structure d'un nœud de l'arbre
typedef struct NoeudHuffman {
    char caractere;              // Utile uniquement pour les feuilles
    unsigned int freq;           // Le critère de poids
    struct NoeudHuffman *gauche; // Bit 0
    struct NoeudHuffman *droite; // Bit 1
} NoeudHuffman;

// --- GESTION MEMOIRE ---
NoeudHuffman* nouveauNoeud(char caractere, unsigned int freq);
int estFeuille(NoeudHuffman* racine);
void libererArbre(NoeudHuffman* racine);

// --- LOGIQUE METIER ---
NoeudHuffman* construireArbreHuffman(char caracteres[], int frequences[], int taille);
void afficherCodes(NoeudHuffman* racine, int tableau[], int sommet);
void stockerCodes(NoeudHuffman* racine, int tableau[], int sommet, char codes[][MAX_TREE_HT]);
void genererCodesHuffman(char caracteres[], int frequences[], int taille);

// --- UTILITAIRES ---
void calculerFrequences(char* texte, int longueur, char caracteres[], int frequences[], int* tailleAlphabet);
char* encoderTexte(char* texte, int longueur, char codes[][MAX_TREE_HT]);
NoeudHuffman* reconstruireArbre(char codes[][MAX_TREE_HT]);
char* decoderTexte(char* texteEncode, NoeudHuffman* racine);

// --- FICHIERS ---
char* lireFichier(const char* nomFichier, int* longueur);
void sauvegarderBinaire(const char* nomFichier, char* chaineBits);
char* chargerBinaire(const char* nomFichier);
void sauvegarderCodes(const char* nomFichier, char codes[][MAX_TREE_HT], char caracteres[], int frequences[], int taille);
int chargerCodes(const char* nomFichier, char codes[][MAX_TREE_HT]);

// --- FACADES ---
void compresserFichier(const char* fichierEntree, const char* fichierCodes, const char* fichierSortie);
void decompresserFichier(const char* fichierCodes, const char* fichierEncode, const char* fichierSortie);

#endif
