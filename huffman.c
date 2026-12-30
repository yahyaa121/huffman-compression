#include "huffman.h"
#include "tas_min.h"

/*
 * Fonction utilitaire pour créer un nouveau nœud de l'arbre.
 * J'initialise les fils à NULL car ce sera potentiellement une feuille.
 */
NoeudHuffman* nouveauNoeud(char caractere, unsigned int freq) {
    NoeudHuffman* noeud = (NoeudHuffman*)malloc(sizeof(NoeudHuffman));
    if (!noeud) {
        printf(ROUGE "Erreur d'allocation memoire !\n" RESET);
        exit(1);
    }
    noeud->caractere = caractere;
    noeud->freq = freq;
    noeud->gauche = noeud->droite = NULL;
    return noeud;
}

/*
 * Prédicat pour savoir si on est arrivé au bout d'une branche.
 * Utile pour le parcours récursif lors de la génération des codes.
 */
int estFeuille(NoeudHuffman* racine) {
    return (racine->gauche == NULL && racine->droite == NULL);
}

/*
 * Nettoyage propre de la mémoire.
 * J'utilise un parcours Post-Order (gauche -> droite -> racine)
 * pour être sûr de libérer les enfants avant le parent.
 */
void libererArbre(NoeudHuffman* racine) {
    if (!racine) return;
    libererArbre(racine->gauche);
    libererArbre(racine->droite);
    free(racine);
}

/*
 * ALGORITHME PRINCIPAL DE HUFFMAN
 * C'est ici que la magie opère :
 * 1. On met tous les caractères dans un Tas Min (pour avoir accès rapide aux min).
 * 2. On boucle tant qu'il reste plus d'un nœud.
 * 3. A chaque tour, on fusionne les 2 plus petits fréquences.
 */
NoeudHuffman* construireArbreHuffman(char caracteres[], int frequences[], int taille) {
    NoeudHuffman *gauche, *droite, *sommet;

    // Cas limite : si le fichier ne contient qu'un seul type de caractère
    if (taille == 1) {
        sommet = nouveauNoeud('\0', frequences[0]);
        sommet->gauche = nouveauNoeud(caracteres[0], frequences[0]);
        return sommet;
    }

    // Initialisation de la file de priorité (Tas Min)
    TasMin* tasMin = creerEtConstruireTasMin(caracteres, frequences, taille);

    // Boucle gloutonne : on réduit le tas jusqu'à obtenir la racine unique
    while (!estTailleUn(tasMin)) {
        // On récupère les deux nœuds les moins fréquents
        gauche = extraireTasMin(tasMin);
        droite = extraireTasMin(tasMin);

        // On crée un nœud interne (parent) dont la fréquence est la somme des deux
        sommet = nouveauNoeud('$', gauche->freq + droite->freq);
        sommet->gauche = gauche;
        sommet->droite = droite;

        // On remet ce nouveau "gros" nœud dans le tas pour la suite
        insererTasMin(tasMin, sommet);
    }

    // Le dernier élément restant est la racine de mon arbre complet
    NoeudHuffman* racine = extraireTasMin(tasMin);
    libererTasMin(tasMin); // On n'a plus besoin de la structure du tas
    return racine;
}

/*
 * Parcours récursif de l'arbre pour déterminer le code binaire de chaque char.
 * Gauche = '0', Droite = '1'.
 */
void stockerCodes(NoeudHuffman* racine, int tableau[], int sommet, char codes[][MAX_TREE_HT]) {
    // Descente à gauche
    if (racine->gauche) {
        tableau[sommet] = 0;
        stockerCodes(racine->gauche, tableau, sommet + 1, codes);
    }
    // Descente à droite
    if (racine->droite) {
        tableau[sommet] = 1;
        stockerCodes(racine->droite, tableau, sommet + 1, codes);
    }
    // Si c'est une feuille, on a trouvé un caractère -> on sauvegarde son code
    if (estFeuille(racine)) {
        int i;
        unsigned char idx = (unsigned char)racine->caractere;
        // Conversion du chemin (int[]) en chaîne de caractères ("0101...")
        for (i = 0; i < sommet; i++) codes[idx][i] = (char)(tableau[i] + '0');
        codes[idx][sommet] = '\0';
    }
}

/*
 * Fonction d'affichage pour le debug, permet de visualiser la table.
 */
void afficherCodes(NoeudHuffman* racine, int tableau[], int sommet) {
    if (racine->gauche) { tableau[sommet] = 0; afficherCodes(racine->gauche, tableau, sommet + 1); }
    if (racine->droite) { tableau[sommet] = 1; afficherCodes(racine->droite, tableau, sommet + 1); }
    if (estFeuille(racine)) {
        char c_aff[5];
        // Gestion des caractères spéciaux pour l'affichage console
        if (racine->caractere == ' ') strcpy(c_aff, "SPC");
        else if (racine->caractere == '\n') strcpy(c_aff, "\\n");
        else sprintf(c_aff, "'%c'", racine->caractere);

        printf(" | %-5s | ", c_aff);
        printf(VERT_VIF "%-15s" RESET, ""); // Espacement visuel
        for (int i = 0; i < sommet; i++) printf("%d", tableau[i]);
        printf("\n");
    }
}

// Wrapper pour générer et afficher les codes (utilisé dans les tests unitaires)
void genererCodesHuffman(char caracteres[], int frequences[], int taille) {
    NoeudHuffman* racine = construireArbreHuffman(caracteres, frequences, taille);
    int tableau[MAX_TREE_HT];

    printf("\n");
    printf(CYAN " +-------+------------------+\n");
    printf(" | CHAR  | CODE HUFFMAN     |\n");
    printf(" +-------+------------------+\n" RESET);
    afficherCodes(racine, tableau, 0);
    printf(CYAN " +-------+------------------+\n" RESET);

    libererArbre(racine);
}

/*
 * Analyse statistique du fichier : on compte combien de fois apparaît chaque octet.
 */
void calculerFrequences(char* texte, int longueur, char caracteres[], int frequences[], int* tailleAlphabet) {
    int freq[MAX_ALPHABET] = {0};
    int i;

    // Histogramme simple
    for (i = 0; i < longueur; i++) freq[(unsigned char)texte[i]]++;

    // On ne garde que les caractères qui existent vraiment (freq > 0)
    *tailleAlphabet = 0;
    for (i = 0; i < MAX_ALPHABET; i++) {
        if (freq[i] > 0) {
            caracteres[*tailleAlphabet] = (char)i;
            frequences[*tailleAlphabet] = freq[i];
            (*tailleAlphabet)++;
        }
    }
}

/*
 * Lecture binaire du fichier source.
 * J'utilise le mode "rb" pour éviter les transformations automatiques de fin de ligne.
 */
char* lireFichier(const char* nomFichier, int* longueur) {
    FILE* fichier = fopen(nomFichier, "rb");
    if (!fichier) return NULL;

    // Astuce pour récupérer la taille du fichier
    fseek(fichier, 0, SEEK_END);
    *longueur = ftell(fichier);
    fseek(fichier, 0, SEEK_SET);

    char* contenu = malloc(*longueur + 1);
    if(contenu) {
        fread(contenu, 1, *longueur, fichier);
        contenu[*longueur] = '\0'; // Sécurité
    }
    fclose(fichier);
    return contenu;
}

/*
 * Transformation du texte en suite de '0' et de '1'.
 * J'alloue la mémoire en une seule fois pour optimiser les performances.
 */
char* encoderTexte(char* texte, int longueur, char codes[][MAX_TREE_HT]) {
    int i;
    size_t tailleTotal = 0;

    // Étape 1 : Pré-calcul de la taille nécessaire
    for(i = 0; i < longueur; i++) {
        unsigned char idx = (unsigned char)texte[i];
        size_t longueurCode = strlen(codes[idx]);
        if(longueurCode == 0) {
            printf(ROUGE "\n[ERREUR] Code manquant pour 0x%02X\n" RESET, idx);
            return NULL;
        }
        tailleTotal += longueurCode;
    }

    printf(CYAN "[DEBUG] Taille encodee calculee : %zu bits\n" RESET, tailleTotal);

    // Étape 2 : Allocation du buffer final
    char* buffer = malloc(tailleTotal + 1);
    if(!buffer) {
        printf(ROUGE "[ERREUR] Pas assez de RAM pour l'encodage\n" RESET);
        return NULL;
    }

    // Étape 3 : Remplissage (copie des codes)
    char* ptr = buffer;
    for(i = 0; i < longueur; i++) {
        unsigned char idx = (unsigned char)texte[i];
        char* code = codes[idx];

        // Copie optimisée caractère par caractère
        while(*code) {
            *ptr++ = *code++;
        }

        // Barre de progression pour les gros fichiers
        if(longueur > 10000 && i % 10000 == 0) {
            printf(CYAN "\r[DEBUG] Encodage : %d/%d (%.1f%%)" RESET, i, longueur, (100.0f * i) / longueur);
            fflush(stdout);
        }
    }
    if(longueur > 10000) printf("\n");
    *ptr = '\0';
    return buffer;
}

// Ecriture simple de la chaîne de bits dans un fichier texte
void sauvegarderBinaire(const char* nomFichier, char* chaineBits) {
    FILE* fichier = fopen(nomFichier, "w");
    if(fichier) {
        fprintf(fichier, "%s", chaineBits);
        fclose(fichier);
    }
}

// Lecture de la chaîne encodée
char* chargerBinaire(const char* nomFichier) {
    FILE* fichier = fopen(nomFichier, "r");
    if (!fichier) return NULL;
    fseek(fichier, 0, SEEK_END);
    long taille = ftell(fichier);
    fseek(fichier, 0, SEEK_SET);
    char* contenu = malloc(taille + 1);
    if(contenu) {
        fread(contenu, 1, taille, fichier);
        contenu[taille] = '\0';
    }
    fclose(fichier);
    return contenu;
}

/*
 * Sauvegarde de la table de traduction (Dictionnaire).
 * Format : Caractère + Code binaire + Fréquence
 */
void sauvegarderCodes(const char* nomFichier, char codes[][MAX_TREE_HT], char caracteres[], int frequences[], int taille) {
    FILE* fichier = fopen(nomFichier, "w");
    if (!fichier) return;
    fprintf(fichier, "%d\n", taille); // On stocke d'abord le nombre d'entrées
    for (int i = 0; i < taille; i++) {
        unsigned char c = (unsigned char)caracteres[i];
        // Echappement des caractères invisibles pour ne pas casser le fichier
        if (c == ' ') fprintf(fichier, "\\s");
        else if (c == '\n') fprintf(fichier, "\\n");
        else if (c == '\r') fprintf(fichier, "\\r");
        else if (c == '\t') fprintf(fichier, "\\t");
        else fprintf(fichier, "%c", c);
        fprintf(fichier, " %s %d\n", codes[c], frequences[i]);
    }
    fclose(fichier);
}

// Rechargement du dictionnaire pour la décompression
int chargerCodes(const char* nomFichier, char codes[][MAX_TREE_HT]) {
    FILE* fichier = fopen(nomFichier, "r");
    if (!fichier) return 0;
    int taille;
    if (fscanf(fichier, "%d", &taille) != 1) { fclose(fichier); return 0; }

    char bufCar[10], bufCode[MAX_TREE_HT];
    int bufFreq;

    // Reset de sécurité
    for(int k=0; k<MAX_ALPHABET; k++) codes[k][0]='\0';

    while (fscanf(fichier, "%s %s %d", bufCar, bufCode, &bufFreq) == 3) {
        unsigned char idx;
        // Restauration des caractères spéciaux
        if (!strcmp(bufCar, "\\s")) idx = ' ';
        else if (!strcmp(bufCar, "\\n")) idx = '\n';
        else if (!strcmp(bufCar, "\\r")) idx = '\r';
        else if (!strcmp(bufCar, "\\t")) idx = '\t';
        else idx = (unsigned char)bufCar[0];
        strcpy(codes[idx], bufCode);
    }
    fclose(fichier);
    return 1;
}

/*
 * Reconstruction de l'arbre à partir des codes (sans avoir besoin des fréquences).
 * On insère chaque code dans l'arbre branche par branche.
 */
NoeudHuffman* reconstruireArbre(char codes[][MAX_TREE_HT]) {
    NoeudHuffman* racine = nouveauNoeud('$', 0);
    for (int i = 0; i < MAX_ALPHABET; i++) {
        if (codes[i][0]) { // Si un code existe pour ce caractère
            NoeudHuffman* cur = racine;
            for (int j = 0; codes[i][j]; j++) {
                if (codes[i][j] == '0') {
                    if (!cur->gauche) cur->gauche = nouveauNoeud('$', 0);
                    cur = cur->gauche;
                } else {
                    if (!cur->droite) cur->droite = nouveauNoeud('$', 0);
                    cur = cur->droite;
                }
            }
            cur->caractere = (char)i; // On place le caractère sur la feuille
        }
    }
    return racine;
}

// Décodage : on parcourt l'arbre selon les bits (0=gauche, 1=droite)
char* decoderTexte(char* texteEncode, NoeudHuffman* racine) {
    if (!racine) return NULL;
    char* decode = malloc(strlen(texteEncode) + 1); // Allocation max
    if (!decode) return NULL;

    int idx = 0;
    NoeudHuffman* cur = racine;

    for(int i=0; texteEncode[i]; i++) {
        if (texteEncode[i] != '0' && texteEncode[i] != '1') continue; // Ignorer formatage

        if (texteEncode[i] == '0') cur = cur->gauche;
        else cur = cur->droite;

        // Sécurité si le code est invalide
        if (cur == NULL) break;

        // Si on est sur une feuille, on a trouvé le caractère !
        if(estFeuille(cur)) {
            decode[idx++] = cur->caractere;
            cur = racine; // On repart du haut pour le prochain
        }
    }
    decode[idx] = '\0';
    return decode;
}

/* ============================================================================
 * ORCHESTRATION GENERALE DE LA COMPRESSION
 * ============================================================================
 */
void compresserFichier(const char* fIn, const char* fCodes, const char* fOut) {
    int len;

    // --- 1. Lecture du fichier source ---
    printf(CYAN "[DEBUG] Lecture du fichier '%s'...\n" RESET, fIn);
    char* txt = lireFichier(fIn, &len);

    if(!txt) {
        printf(ROUGE "  [ERREUR] Impossible de lire le fichier source\n" RESET);
        return;
    }
    if(len == 0) {
        printf(ROUGE "  [ERREUR] Le fichier est vide !\n" RESET);
        free(txt);
        return;
    }

    // Affichage de l'en-tête
    printf("\n");
    printf(GRAS CYAN_VIF " +------------------------------------------+\n");
    printf(" |            COMPRESSION HUFFMAN           |\n");
    printf(" +------------------------------------------+\n" RESET);
    printf(" | Source : %-31s |\n", fIn);

    // --- 2. Analyse des fréquences ---
    char car[MAX_ALPHABET];
    int freq[MAX_ALPHABET];
    int nbAlpha;
    calculerFrequences(txt, len, car, freq, &nbAlpha);

    if(nbAlpha == 0) {
        free(txt); return;
    }

    // --- 3. Création de l'arbre ---
    NoeudHuffman* racine = construireArbreHuffman(car, freq, nbAlpha);
    if(!racine) { free(txt); return; }

    // --- 4. Génération des codes ---
    char codes[MAX_ALPHABET][MAX_TREE_HT];
    int tab[MAX_TREE_HT];
    // Init propre
    for(int i = 0; i < MAX_ALPHABET; i++) codes[i][0] = '\0';
    stockerCodes(racine, tab, 0, codes);

    // --- 5. Encodage effectif ---
    printf(CYAN "[DEBUG] Encodage en cours...\n" RESET);
    char* enc = encoderTexte(txt, len, codes);
    if(!enc) {
        free(txt); libererArbre(racine); return;
    }

    // --- 6. Calcul des statistiques (En BITS pour précision) ---
    long originalBits   = (long)len * 8;      // 1 octet = 8 bits
    long compresseBits  = (long)strlen(enc);  // Ici 1 char = 1 bit (simulation)
    long gainBits       = originalBits - compresseBits;

    float tauxCompression = 0.0f;
    if (originalBits > 0) {
        tauxCompression = 100.0f * ((float)gainBits / (float)originalBits);
    }

    // --- 7. Sauvegarde sur disque ---
    sauvegarderCodes(fCodes, codes, car, freq, nbAlpha);
    sauvegarderBinaire(fOut, enc);

    // --- 8. Affichage du bilan ---
    printf(" +------------------------------------------+\n");
    printf(" | Fichier original    : %-10ld bits |\n", originalBits);
    printf(" | Fichier compresse   : %-10ld bits |\n", compresseBits);
    printf(" | Gain                : %-10ld bits |\n", gainBits);
    printf(" | Taux de compression : %-6.2f %%       |\n", tauxCompression);
    printf(" +------------------------------------------+\n");
    printf(" | Table des codes  -> %-20s |\n", fCodes);
    printf(" | Fichier compresse -> %-20s |\n", fOut);
    printf(" +------------------------------------------+\n");
    printf(VERT " | STATUS : SUCCES                          |\n" RESET);
    printf(" +------------------------------------------+\n");

    // Nettoyage final
    free(txt);
    free(enc);
    libererArbre(racine);
}

void decompresserFichier(const char* fCodes, const char* fEnc, const char* fOut) {
    printf("\n");
    printf(GRAS MAGENTA_VIF " +------------------------------------------+\n");
    printf(" |           DECOMPRESSION HUFFMAN          |\n");
    printf(" +------------------------------------------+\n" RESET);

    char codes[MAX_ALPHABET][MAX_TREE_HT];

    // Chargement des données nécessaires
    if(!chargerCodes(fCodes, codes)) { printf(ROUGE "  [ERREUR] Impossible de lire les codes\n" RESET); return; }
    char* bin = chargerBinaire(fEnc);
    if(!bin) { printf(ROUGE "  [ERREUR] Impossible de lire le fichier binaire\n" RESET); return; }

    // Décodage
    NoeudHuffman* racine = reconstruireArbre(codes);
    char* dec = decoderTexte(bin, racine);

    // Ecriture du résultat
    FILE* f = fopen(fOut, "wb");
    if(f) { fwrite(dec, 1, strlen(dec), f); fclose(f); }

    printf(" | Sortie generee    -> %-19s |\n", fOut);
    printf(" +------------------------------------------+\n");
    printf(VERT " | STATUS : SUCCES                          |\n" RESET);
    printf(" +------------------------------------------+\n");

    free(bin); free(dec); libererArbre(racine);
}
