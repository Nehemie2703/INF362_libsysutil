/* ============================================================
 * libsysutil — Module utilitaires chaînes sécurisés
 * Auteurs : KAMGAING Daniel & HAPSIBISIE Nehemie
 * Fichier : src/strutil.c
 * ============================================================ */

#include "../include/strutil.h"
#include <limits.h>

// su_strlcpy 
// Ici on copie un plus (dstsize-1) octets de src vers dst, en s'assurant que dst est toujours terminé par un caractère nul

size_t su_strlcpy (char *dst, const char *src, size_t dstsize)
{
    const char *origine = src;
    if (dstsize !=0){
        size_t reste  = dstsize;
        while (--reste !=0){
            if((*dst++ = *src++) == '\0'){ // On a copié le caractère nul, on peut retourner la longueur de src
                return (size_t)(src - origine -1); // On retourne la longueur de src sans le caractère nul
            }
            *dst = '\0'; // On force le termninateur
        }
    }
    // On finit de compter la longueur de src
    while(*src++);
    return (size_t)(src - origine -1);
}

// su_strcat
// Ici on concatène src à la fin de dst, en s'assurant que dst est toujours terminé par un caractère nul et que la taille de dst ne dépasse pas dstsize
size_t su_strlcat (char *dst, const char *src, size_t dstsize)
{
    char *d  = dst;
    const char *s  = src;
    size_t place  = dstsize;
    size_t longueur_dst; 

    // 1. Trouver la fin de dst
    while (place-- !=0 && *d != '\0'){ // On cherche le caractère nul dans dst
        d++;
    }
    
    longueur_dst = (size_t)(d - dst); 
    place  = dstsize - longueur_dst;

        
    if(place == 0){
        // Si dst est deja plien, on compte juste la longueur de source
        while(*s++);
        return longueur_dst + (size_t)(s - src -1);
    }
        
    // 2. Copier src à la fin de dst
    while(*s != '\0'){
        if(place !=1){
            *d++ = *s; // On copie le caractère
            place--; // On décrémente la place restante
        }
        
        s++; // On passe au caractère suivant de src
    }
    *d = '\0';
    return longueur_dst + (size_t)(s - src); // On retourne la longueur totale de la chaîne résultante
}

// su_itoa
// Ici on convertit un entier en chaîne de caractères dans le tampon buf, en utilisant la base spécifiée
int su_itoa(int val, char *buf, size_t bufsize, int base)
{
    char temp[34];
    char *p = temp + sizeof(temp) - 1;
    unsigned int valeur;
    int negatif = 0; 

    if (base < 2 || base > 16 || bufsize == 0)
        return -1;

    *p = '\0';

    if (base == 10 && val < 0) {
        negatif = 1;
        valeur  = (unsigned int)(-(val + 1)) + 1u;
    } else {
        valeur = (unsigned int)val;
    }

    if (valeur == 0) {
        *--p = '0';
    } else {
        const char chiffres[] = "0123456789abcdef";
        while (valeur != 0) {
            *--p = chiffres[valeur % (unsigned int)base];
            valeur /= (unsigned int)base;
        }
    }

    if (negatif)
        *--p = '-';

    /* ← EN DEHORS du if(negatif), couvre positifs ET négatifs */
    size_t taille = (size_t)(temp + sizeof(temp) - 1 - p);
    if (taille + 1 > bufsize)
        return -1;

    char *out = buf;
    while ((*out++ = *p++))
        ;
    return 0;
}
// su_strtok_r
// Ici on découpe la chaîne str en tokens séparés par le délimiteur delim, version thread-safe
// L'etat entre deux appels est conserve dans *saveptr
// Premier appell : str != NULL, Suivants : str == NULL
char *su_strtok_r (char *str, char delim, char **saveptr){
    char *debut;
    char *curseur;

    debut = (str != NULL) ? str : *saveptr; // Si str est non NULL, on commence à partir de str, sinon on continue à partir de *saveptr

    if(debut == NULL)
        return NULL;

    curseur = debut;
    while(*curseur != '\0' && *curseur !=delim) // On cherche le délimiteur ou la fin de la chaîne
        curseur++;

    if(*curseur == '\0'){
        *saveptr = NULL; // Si on a atteint la fin de la chaîne, on met *saveptr à NULL
    } else {
        *curseur = '\0'; // On remplace le délimiteur par un caractère nul pour terminer le token
        *saveptr = curseur + 1; // On met *saveptr à la position suivante du délimiteur
    }

    return debut; // On retourne le token trouvé
}

// Supprime les espaces en debut et fin 
char *su_trim (char *str){
    
    if (str == NULL)
        return NULL;

    char *debut = str;
    while (*debut == ' ' || *debut == '\t' ||
           *debut == '\n' || *debut == '\r')
        
        debut ++; // On avance le pointeur de début tant qu'on trouve des espaces ou des caractères de contrôle

    // Chaine vide ou que des espaces
    if(*debut == '\0'){
        str[0] = '\0';
        return str;
    }

    // Reculer depuis la fin jusqu'au dernier non-espace
    char *fin = debut;
    while (*fin) fin++;
    fin--;
    while(fin > debut && 
            (*fin == ' ' || *fin == '\t' ||
             *fin == '\n' || *fin == '\r'))
        fin--; // On recule le pointeur de fin tant qu'on trouve des espaces ou des caractères de contrôle

    *(fin + 1) = '\0';

    // Decale si on a saute des espaces au debut
    if (debut != str){
        char *d = str;
        char *s = debut;
        while((*d++ = *s++));
    }
    return str;
}
// su_startswith
// retourne true si 
bool su_startswith(const char *str, const char *prefix){
    if (str == NULL || prefix == NULL)
        return false;

    while(*prefix != '\0'){
        if(*str++ != *prefix++)
            return false;
    }
    return true;
}