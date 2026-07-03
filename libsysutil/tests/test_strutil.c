// Tests des fonctions de strutil.c
// Auteurs KAMGAING Daniel & HAPSIBISIE Nehemie
// Fichier : tests/test_strutil.c

#include <stdio.h>
#include <string.h>
#include "../include/strutil.h"
#include "strutil.h"

// Verifier 
#define VERIF(condition, message) \
    do { \
        if (condition) printf("  [PASS] %s\n", message); \
        else           printf("  [FAIL] %s\n", message); \
    } while(0)

// su_strlcpy
static void tester_strlcpy(void){
    char src[128];
    char dst[32];
    size_t dstsize;

    printf("\n======= Test de su_strlcpy =======\n");
    printf("Entrez la chaine source : ");
    fgets(src, sizeof(src), stdin);
    src[strcspn(src, "\n")] = '\0'; // Supprimer le caractère de nouvelle ligne

    printf("Entrez la taille du buffer destination : ");
    scanf("%zu", &dstsize);
    getchar(); // Consommer le caractère de nouvelle ligne restant
    if(dstsize > 32) dstsize = 32;

    size_t r = su_strlcpy(dst, src, dstsize);
    printf("  Resultat : \"%s\"\n", dst);
    printf("  Retourne : %zu\n", r); 
    VERIF(dst[dstsize -1]== '\0', "nul-temine garanti");
    if(r >= dstsize)
        printf("    => Troncature detectee\n");
    else    
        printf("    => Copie complete\n");
}

// su_strlcat
static void tester_strlcat(void)
{
    char base[64];
    char ajout[64];
    size_t dstsize;

    printf("\n========= Test de su_strlcat ==========\n");
    
    printf("Entrez la chaine de base (dst) : ");
    fgets(base, sizeof(base), stdin);
    base[strcspn(base, "\n")] = '\0';

    printf("Entrez la chaine a concatener (src) : ");
    fgets(ajout, sizeof(ajout), stdin);
    ajout[strcspn(ajout, "\n")] = '\0';

    printf("Entrez la taille totale du buffer : ");
    scanf("%zu", &dstsize);
    getchar();
    if(dstsize > 64) dstsize = 64;

    char buf[64];
    su_strlcpy(buf, base, sizeof(buf));
    
    size_t r = su_strlcat(buf, ajout, dstsize);
    printf(" Resultat : \"%s\"\n", buf);
    printf(" Retourne : %zu\n", r);

    VERIF(buf[dstsize - 1] == '\0' || strlen(buf) < dstsize, "nul-termine garanti");
    if (r >= dstsize)
        printf("    => Troncature detectee\n");
    else 
        printf("    => Concatenation complete\n");
}

static void tester_itoa(void)
{
    int val, base;
    char buf[64];

    printf("\n========= Test de su_sitoa ==========\n");
    printf("Entrez un entier : ");
    scanf("%d", &val);
    getchar();
    
    printf("Entrez la base (2, 8, 10, 16) : ");
    scanf("%d", &base);
    getchar();

    int r = su_itoa(val, buf, sizeof(buf), base);
    if (r == 0)
        printf("Resulat : \"%s\"\n", buf);
    else 
        printf("Erreur : base invalide ou buffer trop petit\n");

    VERIF(r == 0, "Conversion reussie");
}

static void tester_strtok_r(void)
{
    char chaine[256];
    char delim_str[4];
    char *save;

    printf("\n========= Test de su_stock_r ==========\n");
    printf("Entrez une chaine à decouper : ");
    fgets(chaine, sizeof(chaine), stdin);
    chaine[strcspn(chaine, "\n")] = '\0';

    printf("Entrez le delimiteur (1 caractere) : ");
    fgets(delim_str, sizeof(delim_str), stdin);
    char delim  = delim_str[0];

    printf("Token trouves : \n");
    int i = 0;
    char *tok = su_strtok_r(chaine, delim, &save);

    while(tok != NULL){
        printf("    [%d]\"%s\"\n", i++, tok);
        tok  = su_strtok_r(NULL, delim, &save);
    }

    if(i ==0)
        printf("    (aucun token)\n");
}

// su_trim
static void tester_trim(void)
{
    char buf[256];

    printf("\n========= Test de su_trim ==========\n");
    printf("Entrez une chaine (avec expaces/tabultaions) : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';

    printf("    \"%s\"\n", buf);
    su_trim(buf);
    printf("    \"%s\"\n", buf);

    VERIF(1, "trim execute");

}

static void tester_startswith(void){
    char str[128], prefix[64];

    printf("\n========= Test de su_startswith ==========\n");
    printf("Entrez la chaine principale : ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    printf("Entrez le prefixe a verifier : ");
    fgets(prefix, sizeof(prefix), stdin);
    prefix[strcspn(prefix, "\n")] = '\0';

    int r = su_startswith(str, prefix);
    printf("  \"%s\" commence par \"%s\" ? %s\n",
           str, prefix, r ? "OUI" : "NON");
    VERIF(1, "startswith execute");
}

static void afficher_menu(void)
{
    printf("\n╔══════════════════════════════════════════╗\n");
    printf("║   Tests strutil — KAMGAING / HAPSIBISIE  ║\n");
    printf("╠══════════════════════════════════════════╣\n");
    printf("║  1. Tester su_strlcpy                    ║\n");
    printf("║  2. Tester su_strlcat                    ║\n");
    printf("║  3. Tester su_itoa                       ║\n");
    printf("║  4. Tester su_strtok_r                   ║\n");
    printf("║  5. Tester su_trim                       ║\n");
    printf("║  6. Tester su_startswith                 ║\n");
    printf("║  0. Quitter                              ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("  Votre choix : ");
}

int main(void)
{
    int choix;

    do {
        afficher_menu();
        scanf("%d", &choix);
        getchar();

        switch (choix) {
            case 1: tester_strlcpy();    break;
            case 2: tester_strlcat();    break;
            case 3: tester_itoa();       break;
            case 4: tester_strtok_r();   break;
            case 5: tester_trim();       break;
            case 6: tester_startswith(); break;
            case 0: printf("\n  Au revoir !\n\n"); break;
            default: printf("  Option invalide, reessayez.\n"); break;
        }
    } while (choix != 0);

    return 0;
}
