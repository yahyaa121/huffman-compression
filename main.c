#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"
#include "tas_min.h"
#include "couleurs.h"

// Prototypes locaux
void afficherBanniere(void);
void afficherMenu(void);
void executerTests(void);
void testerTasMin(void);

int main(void) {
    int choix;
    // Buffers pour stocker les noms de fichiers
    char f1[256], f2[256], f3[256];

    INIT_COULEURS(); // Pour Windows
    afficherBanniere();

    // Boucle principale du menu
    do {
        afficherMenu();
        // Sécurisation de la saisie utilisateur
        if (scanf("%d", &choix) != 1) { while(getchar()!='\n'); choix=-1; }
        while(getchar()!='\n'); // Vider le buffer clavier

        switch(choix) {
            case 1:
                executerTests();
                break;
            case 2:
                printf("\n" CYAN " [COMPRESSION]" RESET "\n");
                // Utilisation de fgets pour lire les noms de fichiers avec espaces
                printf("  Fichier source (ex: input.txt) : "); fgets(f1, 256, stdin); f1[strcspn(f1, "\n")] = 0;
                printf("  Fichier codes  (ex: codes.txt) : "); fgets(f2, 256, stdin); f2[strcspn(f2, "\n")] = 0;
                printf("  Fichier sortie (ex: out.bin)   : "); fgets(f3, 256, stdin); f3[strcspn(f3, "\n")] = 0;
                compresserFichier(f1, f2, f3);
                break;
            case 3:
                printf("\n" MAGENTA " [DECOMPRESSION]" RESET "\n");
                printf("  Fichier codes  (ex: codes.txt) : "); fgets(f1, 256, stdin); f1[strcspn(f1, "\n")] = 0;
                printf("  Fichier entree (ex: out.bin)   : "); fgets(f2, 256, stdin); f2[strcspn(f2, "\n")] = 0;
                printf("  Fichier sortie (ex: decode.txt): "); fgets(f3, 256, stdin); f3[strcspn(f3, "\n")] = 0;
                decompresserFichier(f1, f2, f3);
                break;
            case 0:
                printf("\n" GRAS BLEU "  [FERMETURE] Au revoir !" RESET "\n\n");
                break;
            default:
                printf("\n" ROUGE "  [ERREUR] Choix invalide." RESET "\n");
        }
    } while(choix != 0);
    return 0;
}

void afficherBanniere(void) {
    printf(BLEU_VIF "\n");
    printf(" +------------------------------------------+\n");
    printf(" |        PROJET HUFFMAN - Yahya HALLAL           |\n");
    printf(" +------------------------------------------+\n" RESET);
}

void afficherMenu(void) {
    printf("\n" GRAS " MENU PRINCIPAL :" RESET "\n");
    printf(" ----------------\n");
    printf(" " CYAN    "1." RESET " Lancer les Tests Unitaires\n");
    printf(" " JAUNE   "2." RESET " Compresser un fichier\n");
    printf(" " MAGENTA "3." RESET " Decompresser un fichier\n");
    printf(" " ROUGE   "0." RESET " Quitter\n");
    printf("\n " GRAS "Votre choix > " RESET);
}

/*
 * Suite de tests pour valider les composants indépendamment
 * avant de tester sur des vrais fichiers.
 */
void executerTests(void) {
    printf("\n" GRAS BLANC_VIF " === SUITE DE TESTS ===" RESET "\n");
    testerTasMin();

    printf("\n");
    TITRE(" [TEST 2] HUFFMAN (Exemple Cours)");
    printf("\n");
    // Test avec les valeurs vues en cours pour vérifier la théorie
    char c[]={'a','b','c','d','e','f'}; int f[]={5,9,12,13,16,45};
    genererCodesHuffman(c, f, 6);
    printf("\n" GRAS BLANC_VIF " === FIN DES TESTS ===" RESET "\n");
}

void testerTasMin(void) {
    printf("\n");
    TITRE(" [TEST 1] STRUCTURE TAS MIN");
    printf("\n Insertion : 45, 25, 13, 12, 9, 5\n");

    TasMin* t = creerTasMin(10);
    insererTasMin(t, nouveauNoeud('f',45)); insererTasMin(t, nouveauNoeud('b',25));
    insererTasMin(t, nouveauNoeud('d',13)); insererTasMin(t, nouveauNoeud('c',12));
    insererTasMin(t, nouveauNoeud('e',9));  insererTasMin(t, nouveauNoeud('a',5));

    printf(" Extraction: ");
    int prev = 0, ok = 1;
    // On vide le tas : les valeurs doivent sortir dans l'ordre croissant
    while(t->taille > 0) {
        NoeudHuffman* n = extraireTasMin(t);
        printf("%d ", n->freq);
        if(n->freq < prev) ok = 0;
        prev = n->freq;
        free(n);
    }
    libererTasMin(t);
    printf("\n Resultat  : %s\n", ok ? VERT "SUCCES (Ordre Croissant)" RESET : ROUGE "ECHEC" RESET);
}
