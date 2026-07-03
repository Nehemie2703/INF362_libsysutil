/* ============================================================
 * libsysutil — Tests interactifs du module llist
 * Auteurs : KAMGAING Daniel & HAPSIBISIE Nehemie
 * Fichier : tests/test_llist.c
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/llist.h"

#define VERIF(condition, message) \
    do { \
        if (condition) printf("  [PASS] %s\n", message); \
        else           printf("  [FAIL] %s\n", message); \
    } while(0)

/* ── fonctions utilitaires ────────────────────────────────── */

/* affiche un entier — utilisee par ll_foreach */
static void afficher_int(void *data, size_t idx)
{
    printf("    [%zu] = %d\n", idx, *(int *)data);
}

/* compare deux entiers — utilisee par ll_remove */
static int comparer_int(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

/* ── test creation ────────────────────────────────────────── */
static void tester_creation(void)
{
    printf("\n========= Test ll_create ==========\n");

    LList *l = ll_create(free);
    VERIF(l != NULL,          "liste creee non NULL");
    VERIF(l->head == NULL,    "head = NULL");
    VERIF(l->tail == NULL,    "tail = NULL");
    VERIF(l->length == 0,     "length = 0");
    VERIF(l->free_data == free, "free_data = free");

    ll_destroy(&l);
    VERIF(l == NULL, "liste detruite : pointeur = NULL");
}

/* ── test push_back ───────────────────────────────────────── */
static void tester_push_back(void)
{
    printf("\n========= Test ll_push_back ==========\n");

    LList *l = ll_create(free);
    int nb;

    printf("Combien d'elements voulez-vous ajouter ? ");
    scanf("%d", &nb);
    getchar();

    for (int i = 0; i < nb; i++) {
        int *val = malloc(sizeof(int));
        printf("  Entrez la valeur %d : ", i + 1);
        scanf("%d", val);
        getchar();
        ll_push_back(l, val);
    }

    VERIF(l->length == (size_t)nb, "length correcte apres push_back");
    printf("  Liste apres push_back :\n");
    ll_foreach(l, afficher_int);

    ll_destroy(&l);
}

/* ── test push_front ──────────────────────────────────────── */
static void tester_push_front(void)
{
    printf("\n========= Test ll_push_front ==========\n");

    LList *l = ll_create(free);
    int nb;

    printf("Combien d'elements voulez-vous ajouter en tete ? ");
    scanf("%d", &nb);
    getchar();

    for (int i = 0; i < nb; i++) {
        int *val = malloc(sizeof(int));
        printf("  Entrez la valeur %d : ", i + 1);
        scanf("%d", val);
        getchar();
        ll_push_front(l, val);
    }

    VERIF(l->length == (size_t)nb, "length correcte apres push_front");
    printf("  Liste apres push_front (ordre inverse) :\n");
    ll_foreach(l, afficher_int);

    ll_destroy(&l);
}

/* ── test pop_front ───────────────────────────────────────── */
static void tester_pop_front(void)
{
    printf("\n========= Test ll_pop_front ==========\n");

    LList *l = ll_create(free);

    /* on remplit avec 3 valeurs fixes */
    int *v1 = malloc(sizeof(int)); *v1 = 10;
    int *v2 = malloc(sizeof(int)); *v2 = 20;
    int *v3 = malloc(sizeof(int)); *v3 = 30;
    ll_push_back(l, v1);
    ll_push_back(l, v2);
    ll_push_back(l, v3);

    printf("  Liste initiale :\n");
    ll_foreach(l, afficher_int);

    int nb_pop;
    printf("Combien d'elements voulez-vous retirer en tete ? ");
    scanf("%d", &nb_pop);
    getchar();

    for (int i = 0; i < nb_pop; i++) {
        void *d = ll_pop_front(l);
        if (d != NULL) {
            printf("  pop_front => %d\n", *(int *)d);
            free(d);
        } else {
            printf("  pop_front => liste vide\n");
        }
    }

    VERIF(l->length == (size_t)(3 - nb_pop) || l->length == 0,
          "length correcte apres pop");
    printf("  Liste restante :\n");
    ll_foreach(l, afficher_int);

    ll_destroy(&l);
}

/* ── test get ─────────────────────────────────────────────── */
static void tester_get(void)
{
    printf("\n========= Test ll_get ==========\n");

    LList *l = ll_create(free);

    int *v1 = malloc(sizeof(int)); *v1 = 100;
    int *v2 = malloc(sizeof(int)); *v2 = 200;
    int *v3 = malloc(sizeof(int)); *v3 = 300;
    ll_push_back(l, v1);
    ll_push_back(l, v2);
    ll_push_back(l, v3);

    printf("  Liste : [100, 200, 300]\n");

    size_t index;
    printf("Entrez un index a consulter : ");
    scanf("%zu", &index);
    getchar();

    void *result = ll_get(l, index);
    if (result != NULL)
        printf("  ll_get(%zu) = %d\n", index, *(int *)result);
    else
        printf("  ll_get(%zu) = NULL (hors bornes)\n", index);

    VERIF(ll_get(l, 99) == NULL, "index hors bornes retourne NULL");
    VERIF(ll_get(l, 0) != NULL,  "index 0 valide");

    ll_destroy(&l);
}

/* ── test remove ──────────────────────────────────────────── */
static void tester_remove(void)
{
    printf("\n========= Test ll_remove ==========\n");

    LList *l = ll_create(free);

    int *v1 = malloc(sizeof(int)); *v1 = 10;
    int *v2 = malloc(sizeof(int)); *v2 = 20;
    int *v3 = malloc(sizeof(int)); *v3 = 30;
    int *v4 = malloc(sizeof(int)); *v4 = 40;
    ll_push_back(l, v1);
    ll_push_back(l, v2);
    ll_push_back(l, v3);
    ll_push_back(l, v4);

    printf("  Liste initiale :\n");
    ll_foreach(l, afficher_int);

    int cle;
    printf("Entrez la valeur a supprimer : ");
    scanf("%d", &cle);
    getchar();

    int r = ll_remove(l, &cle, comparer_int);
    if (r == 0)
        printf("  Valeur %d supprimee avec succes\n", cle);
    else
        printf("  Valeur %d non trouvee\n", cle);

    VERIF(r == 0 || r == -1, "ll_remove retourne 0 ou -1");
    printf("  Liste apres suppression :\n");
    ll_foreach(l, afficher_int);

    /* test suppression inexistante */
    int fantome = 999;
    int r2 = ll_remove(l, &fantome, comparer_int);
    VERIF(r2 == -1, "suppression inexistante retourne -1");

    ll_destroy(&l);
}

/* ── test foreach ─────────────────────────────────────────── */
static void tester_foreach(void)
{
    printf("\n========= Test ll_foreach ==========\n");

    LList *l = ll_create(free);
    int nb;

    printf("Combien d'elements pour le foreach ? ");
    scanf("%d", &nb);
    getchar();

    for (int i = 0; i < nb; i++) {
        int *val = malloc(sizeof(int));
        printf("  Valeur %d : ", i + 1);
        scanf("%d", val);
        getchar();
        ll_push_back(l, val);
    }

    printf("  Parcours avec ll_foreach :\n");
    ll_foreach(l, afficher_int);
    VERIF(l->length == (size_t)nb, "tous les elements parcourus");

    ll_destroy(&l);
}

/* ── test destroy ─────────────────────────────────────────── */
static void tester_destroy(void)
{
    printf("\n========= Test ll_destroy ==========\n");

    LList *l = ll_create(free);

    int *v1 = malloc(sizeof(int)); *v1 = 1;
    int *v2 = malloc(sizeof(int)); *v2 = 2;
    int *v3 = malloc(sizeof(int)); *v3 = 3;
    ll_push_back(l, v1);
    ll_push_back(l, v2);
    ll_push_back(l, v3);

    printf("  Liste avant destroy : length = %zu\n", l->length);
    ll_destroy(&l);

    VERIF(l == NULL, "pointeur mis a NULL apres destroy");
    printf("  Memoire liberee proprement (verifiable avec valgrind)\n");
}

/* ── tests automatiques ───────────────────────────────────── */
static void tout_tester_auto(void)
{
    printf("\n=== TESTS AUTOMATIQUES ===\n");

    /* creation */
    printf("\n--- ll_create ---\n");
    LList *l = ll_create(free);
    VERIF(l != NULL,       "creation non NULL");
    VERIF(l->length == 0,  "length initiale = 0");
    VERIF(l->head == NULL, "head = NULL");
    VERIF(l->tail == NULL, "tail = NULL");

    /* push_back */
    printf("\n--- ll_push_back ---\n");
    int *a = malloc(sizeof(int)); *a = 10;
    int *b = malloc(sizeof(int)); *b = 20;
    int *c = malloc(sizeof(int)); *c = 30;
    ll_push_back(l, a);
    ll_push_back(l, b);
    ll_push_back(l, c);
    VERIF(l->length == 3,             "length = 3");
    VERIF(*(int *)l->head->data == 10, "head = 10");
    VERIF(*(int *)l->tail->data == 30, "tail = 30");

    /* push_front */
    printf("\n--- ll_push_front ---\n");
    int *z = malloc(sizeof(int)); *z = 0;
    ll_push_front(l, z);
    VERIF(*(int *)l->head->data == 0, "push_front : head = 0");
    VERIF(l->length == 4,             "length = 4");

    /* get */
    printf("\n--- ll_get ---\n");
    VERIF(*(int *)ll_get(l, 0) == 0,  "get[0] = 0");
    VERIF(*(int *)ll_get(l, 1) == 10, "get[1] = 10");
    VERIF(*(int *)ll_get(l, 3) == 30, "get[3] = 30");
    VERIF(ll_get(l, 99) == NULL,      "get[99] = NULL");

    /* pop_front */
    printf("\n--- ll_pop_front ---\n");
    void *popped = ll_pop_front(l);
    VERIF(*(int *)popped == 0, "pop_front = 0");
    VERIF(l->length == 3,      "length = 3 apres pop");
    free(popped);

    /* remove */
    printf("\n--- ll_remove ---\n");
    int cle = 20;
    int r = ll_remove(l, &cle, comparer_int);
    VERIF(r == 0,         "remove 20 : trouve");
    VERIF(l->length == 2, "length = 2 apres remove");
    int fantome = 999;
    VERIF(ll_remove(l, &fantome, comparer_int) == -1, "remove 999 : non trouve");

    /* foreach */
    printf("\n--- ll_foreach ---\n");
    printf("  Contenu final :\n");
    ll_foreach(l, afficher_int);

    /* destroy */
    printf("\n--- ll_destroy ---\n");
    ll_destroy(&l);
    VERIF(l == NULL, "pointeur NULL apres destroy");
}

/* ── menu ─────────────────────────────────────────────────── */
static void afficher_menu(void)
{
    printf("\n╔══════════════════════════════════════════╗\n");
    printf("║    Tests llist — KAMGAING / HAPSIBISIE   ║\n");
    printf("╠══════════════════════════════════════════╣\n");
    printf("║  1. Tester ll_create                     ║\n");
    printf("║  2. Tester ll_push_back                  ║\n");
    printf("║  3. Tester ll_push_front                 ║\n");
    printf("║  4. Tester ll_pop_front                  ║\n");
    printf("║  5. Tester ll_get                        ║\n");
    printf("║  6. Tester ll_remove                     ║\n");
    printf("║  7. Tester ll_foreach                    ║\n");
    printf("║  8. Tester ll_destroy                    ║\n");
    printf("║  9. Tout tester (automatique)            ║\n");
    printf("║  0. Quitter                              ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("  Votre choix : ");
}

/* ── main ─────────────────────────────────────────────────── */
int main(void)
{
    int choix;

    do {
        afficher_menu();
        scanf("%d", &choix);
        getchar();

        switch (choix) {
            case 1: tester_creation();   break;
            case 2: tester_push_back();  break;
            case 3: tester_push_front(); break;
            case 4: tester_pop_front();  break;
            case 5: tester_get();        break;
            case 6: tester_remove();     break;
            case 7: tester_foreach();    break;
            case 8: tester_destroy();    break;
            case 9: tout_tester_auto();  break;
            case 0: printf("\n  Au revoir !\n\n"); break;
            default: printf("  Option invalide.\n"); break;
        }
    } while (choix != 0);

    return 0;
}