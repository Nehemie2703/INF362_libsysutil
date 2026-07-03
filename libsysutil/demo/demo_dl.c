/* ============================================================
 * demo/demo_dl.c
 * Démonstration de chargement dynamique avec dlopen
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "../include/llist.h"

/* Fonction utilisée par ll_foreach */
static void afficher_int(void *data, size_t idx)
{
    printf("[%zu] = %d\n", idx, *(int *)data);
}

int main(void)
{
    void *handle;

    handle = dlopen("./lib/libsysutil.so", RTLD_LAZY);

    if (handle == NULL)
    {
        fprintf(stderr, "Erreur dlopen : %s\n", dlerror());
        return EXIT_FAILURE;
    }

    dlerror();

    LList *(*p_ll_create)(void (*)(void *));
    int (*p_ll_push_back)(LList *, void *);
    void (*p_ll_foreach)(const LList *, void (*)(void *, size_t));
    void (*p_ll_destroy)(LList **);

    p_ll_create = dlsym(handle, "ll_create");
    p_ll_push_back = dlsym(handle, "ll_push_back");
    p_ll_foreach = dlsym(handle, "ll_foreach");
    p_ll_destroy = dlsym(handle, "ll_destroy");

    char *err = dlerror();

    if (err != NULL)
    {
        fprintf(stderr, "Erreur dlsym : %s\n", err);
        dlclose(handle);
        return EXIT_FAILURE;
    }

    LList *liste = p_ll_create(free);

    for (int i = 1; i <= 5; i++)
    {
        int *v = malloc(sizeof(int));
        *v = i * 10;
        p_ll_push_back(liste, v);
    }

    printf("Contenu de la liste chargee dynamiquement :\n");
    p_ll_foreach(liste, afficher_int);

    p_ll_destroy(&liste);

    dlclose(handle);

    return EXIT_SUCCESS;
}