// libsysutil - Module liste chainee generique
// Auteurs: KAMGAING Daniel & HAPSIBISIE Nehemie

#include "../include/llist.h"
#include <stdio.h>
#include <stdlib.h>

// LL_create
// Alloue et initialise une liste vide 
LList *ll_create (void (*free_data)(void *))
{
    LList *liste = malloc(sizeof(LList));
    if(liste == NULL)
        return NULL;

    liste->head = NULL;
    liste->tail = NULL;
    liste->length = 0;
    liste->free_data = free_data;
    return liste;
}

// Alloue un nouveau noeud
static LLNode *noeud_nouveau(void *data)
{
    LLNode *n = malloc(sizeof(LLNode));
    if (n == NULL)
        return NULL;
    
    n->data = data;
    n->next = NULL;
    return n;
}

// Ajouter une donne en queue de la liste 
// Retourne 0 si OK, -1 si echec d'allocation
int ll_push_back(LList *l, void *data)
{
    if (l == NULL)
        return -1;

    LLNode *nouveau = noeud_nouveau(data);
    if(nouveau == NULL)
        return -1;

    if(l->tail == NULL){
        // Si liste vide la tete et a taille pointent sur un seul noeud
        l->head = nouveau;
        l->tail = nouveau;
    }else{
        // Liste non vide : On chaine apres le dernier noeurd
        l->tail->next = nouveau;
        l->tail = nouveau;
    }
    l->length++;
    return 0;
}
// AJoute une donne en tete de liste
int ll_push_front(LList *l, void *data)
{
    if(l == NULL)
        return -1;

    LLNode *nouveau = noeud_nouveau(data);

    if(nouveau == NULL)
        return -1;

    nouveau->next = l->head; // Le nouveau point vers l'ancienne
    l->head = nouveau;
    
    if(l->tail == NULL)
        l->tail = nouveau;
    
    l->length++;
    return 0;
}

//Retire le premier noeud et retourne sa donnee
void *ll_pop_front (LList *l)
{
    if (l == NULL || l->head == NULL)
        return NULL;

    LLNode *noeud_retire = l->head;
    void *donnee = noeud_retire->data;

    l->head = noeud_retire->next;

    if(l->head == NULL)
        l->tail = NULL;
    
    free(noeud_retire);
    l->length--;

    return donnee;
}

// Acces par index en O(n) : on parcourt depuis la tete
// Retrourne NULL si index est superieur a la taille
void *ll_get (const LList *l, size_t index)
{
    if(l == NULL || index >= l->length)
        return NULL;
    
    LLNode *courant = l->head;
    size_t i = 0;

    while (i < index) {
        courant = courant->next;
        i++;
    }
    return courant->data;
}

// Cherche une donne avec cmp (retourne 0 si egal)
// Supprime le premier noeud trouve
// Appelle free_data sur la donnee si non NULL
int ll_remove (LList *l, void *data, int (*cmp)(const void*, const void*))
{
    if(l == NULL || cmp == NULL)
        return -1;

    LLNode *precedent = NULL;
    LLNode *courant = l->head;

    while(courant != NULL){
        if(cmp(courant->data, data) == 0){
            if(precedent == NULL)
                l->head = courant->next;
            else    
                precedent->next = courant->next;

            if(courant == l->tail)
                l->tail = precedent;

            if(l->free_data != NULL)
                l->free_data(courant->data);

            free(courant);
            l->length --;
            return 0;
        }
        precedent = courant;
        courant = courant->next;
    }
    return -1;
}

// Parcourt la liste et appelle fn(data, index) sur chaque element
void ll_foreach(const LList *l, void(*fn)(void *data, size_t idx))
{
    if(l == NULL || fn == NULL)
        return;

    LLNode *courant = l->head;
    size_t index = 0;

    while(courant != NULL){
        fn(courant->data, index);
        courant = courant->next;
        index++;
    }
}

// Libere tous les noeuds et leurs donnes via fre_data
// Met *l a NULL pour ecviter la poointeur fantome
void ll_destroy (LList **l)
{
    if(l == NULL || *l == NULL)
        return;
    
    LLNode *courant = (*l)->head;
    
    while(courant != NULL){
        LLNode *suivant = courant->next; // Sauvegarde avant liberation
        if((*l)->free_data != NULL)
        (*l)->free_data(courant->data); // Libere la donne
    
        free(courant);
        courant = suivant;
    }

    free(*l);
    *l = NULL;
    
}