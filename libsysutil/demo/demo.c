/* ============================================================
 * libsysutil — Démonstration interactive : répertoire de contacts
 * Auteurs : KAMGAING Daniel & HAPSIBISIE Nehemie
 * Fichier : demo/demo.c
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/llist.h"
#include "../include/strutil.h"

/* ── structure Contact ────────────────────────────────────── */
typedef struct {
    char nom[64];
    char telephone[15];
    char ville[32];
} Contact;

/* ── afficher un contact ──────────────────────────────────── */
static void afficher_contact(void *data, size_t idx)
{
    Contact *c = (Contact *)data;
    printf("  [%zu] %-20s | %-15s | %s\n",
           idx, c->nom, c->telephone, c->ville);
}

/* ── comparer deux contacts par nom ──────────────────────── */
static int comparer_nom(const void *a, const void *b)
{
    const Contact *ca = (const Contact *)a;
    const Contact *cb = (const Contact *)b;
    return strcmp(ca->nom, cb->nom);
}

/* ── saisir un contact ────────────────────────────────────── */
static Contact *saisir_contact(int numero)
{
    Contact *c = malloc(sizeof(Contact));
    if (c == NULL)
        return NULL;

    printf("\n  -- Contact %d --\n", numero);

    printf("  Nom       : ");
    fgets(c->nom, sizeof(c->nom), stdin);
    c->nom[strcspn(c->nom, "\n")] = '\0';
    su_trim(c->nom);

    printf("  Telephone : ");
    fgets(c->telephone, sizeof(c->telephone), stdin);
    c->telephone[strcspn(c->telephone, "\n")] = '\0';

    printf("  Ville     : ");
    fgets(c->ville, sizeof(c->ville), stdin);
    c->ville[strcspn(c->ville, "\n")] = '\0';

    return c;
}

/* ── afficher separateur ──────────────────────────────────── */
static void separateur(void)
{
    printf("  %-4s %-20s | %-15s | %s\n",
           "No.", "Nom", "Telephone", "Ville");
    printf("  %s\n", "------------------------------------------------");
}

/* ── main ─────────────────────────────────────────────────── */
int main(void)
{
    printf("============================================\n");
    printf("  libsysutil — Repertoire de contacts\n");
    printf("  KAMGAING Daniel & HAPSIBISIE Nehemie\n");
    printf("============================================\n");

    /* ── 1. Creation de la liste ──────────────────────────── */
    LList *repertoire = ll_create(free);
    if (repertoire == NULL) {
        fprintf(stderr, "Erreur : impossible de creer la liste\n");
        return 1;
    }

    /* ── 2. Saisie des 5 contacts ─────────────────────────── */
    printf("\n--- Saisie des 5 contacts ---\n");
    printf("  (villes camerounaises : Yaounde, Douala,");
    printf(" Bafoussam, Garoua, Bertoua)\n");

    for (int i = 1; i <= 5; i++) {
        Contact *c = saisir_contact(i);
        if (c != NULL)
            ll_push_back(repertoire, c);
    }

    /* ── 3. Affichage initial ─────────────────────────────── */
    printf("\n--- Repertoire initial (%zu contacts) ---\n",
           repertoire->length);
    separateur();
    ll_foreach(repertoire, afficher_contact);

    /* ── 4. Recherche par index ───────────────────────────── */
    printf("\n--- Recherche par index ---\n");
    size_t index;
    printf("  Entrez un index a consulter (0 a %zu) : ",
           repertoire->length - 1);
    scanf("%zu", &index);
    getchar();

    Contact *trouve = (Contact *)ll_get(repertoire, index);
    if (trouve != NULL)
        printf("  Trouve : %s — %s — %s\n",
               trouve->nom, trouve->telephone, trouve->ville);
    else
        printf("  Index hors bornes\n");

    /* ── 5. Suppression par nom ───────────────────────────── */
    printf("\n--- Suppression d'un contact par nom ---\n");
    Contact cle;
    printf("  Entrez le nom a supprimer : ");
    fgets(cle.nom, sizeof(cle.nom), stdin);
    cle.nom[strcspn(cle.nom, "\n")] = '\0';
    su_trim(cle.nom);

    int r = ll_remove(repertoire, &cle, comparer_nom);
    if (r == 0)
        printf("  Contact '%s' supprime avec succes\n", cle.nom);
    else
        printf("  Contact '%s' non trouve\n", cle.nom);

    /* ── 6. Tentative suppression inexistant ──────────────── */
    printf("\n--- Tentative suppression contact inexistant ---\n");
    Contact fantome;
    strncpy(fantome.nom, "Inconnu Dupont", sizeof(fantome.nom) - 1);
    fantome.nom[sizeof(fantome.nom) - 1] = '\0';

    int r2 = ll_remove(repertoire, &fantome, comparer_nom);
    if (r2 == -1)
        printf("  Gestion erreur OK : contact inexistant detecte\n");

    /* ── 7. Affichage final ───────────────────────────────── */
    printf("\n--- Repertoire final (%zu contacts) ---\n",
           repertoire->length);
    separateur();
    ll_foreach(repertoire, afficher_contact);

    /* ── 8. Destruction propre ────────────────────────────── */
    ll_destroy(&repertoire);
    printf("\n--- Liste detruite proprement ---\n");
    printf("  repertoire = %s\n",
           repertoire == NULL ? "NULL (OK)" : "non NULL (ERREUR)");

    printf("\n============================================\n");
    printf("  Fin de la demonstration\n");
    printf("============================================\n");

    return 0;
}