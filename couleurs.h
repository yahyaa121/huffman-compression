#ifndef COULEURS_H
#define COULEURS_H

#include <stdio.h>

// Petite astuce pour que les couleurs marchent aussi sur Windows
#ifdef _WIN32
    #include <windows.h>
    #define INIT_COULEURS() do { \
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE); \
        DWORD dwMode = 0; \
        GetConsoleMode(hOut, &dwMode); \
        SetConsoleMode(hOut, dwMode | 0x0004); \
    } while(0)
#else
    #define INIT_COULEURS() do {} while(0)
#endif

// Codes ANSI pour le style
#define RESET       "\033[0m"
#define GRAS        "\033[1m"
#define ROUGE       "\033[31m"
#define VERT        "\033[32m"
#define JAUNE       "\033[33m"
#define BLEU        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define BLANC       "\033[37m"
#define VERT_VIF    "\033[92m"
#define BLEU_VIF    "\033[94m"
#define MAGENTA_VIF "\033[95m"
#define CYAN_VIF    "\033[96m"
#define JAUNE_VIF   "\033[93m"
#define BLANC_VIF   "\033[97m"

// Macros pour uniformiser mes affichages
#define TITRE(txt)      printf(GRAS CYAN_VIF txt RESET)
#define SYM_OK      "[OK]"
#define SYM_ERREUR  "[!!]"
#define SYM_FLECHE  "->"
#define SYM_PUCE    "+"

#endif
