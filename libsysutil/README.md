# libsysutil — Bibliothèque système modulaire en C

**Auteurs :** KAMGAING Daniel Aristide (23U2586) & HAPSIBISIE KOUAYEP Néhémie (23V2207)  
**Matière :** INF362 — Programmation Système  
**Année :** 2025-2026 — Université de Yaoundé I

---

## Prérequis

```bash
gcc --version    # GCC requis
make --version   # Make requis
valgrind         # optionnel, pour les tests mémoire
```

---

## Compilation

### Tout compiler
```bash
cd libsysutil
make
```

### Nettoyer et recompiler depuis zéro
```bash
make re
```

---

## Utilisation des bibliothèques

### Bibliothèque statique
```bash
# Compiler uniquement
make lib-static

# Utiliser dans votre programme
gcc -I include mon_prog.c -L lib -lsysutil -o mon_prog
```

### Bibliothèque dynamique
```bash
# Compiler uniquement
make lib-dynamic

# Utiliser dans votre programme
gcc -I include mon_prog.c -L lib -lsysutil -Wl,-rpath,./lib -o mon_prog
```

---

## Exécution des tests

```bash
# Tests module strutil
./bin/test_strutil

# Tests module llist
./bin/test_llist
```

Dans chaque menu, entrez le numéro de la fonction à tester.  
Entrez `9` pour lancer tous les tests automatiquement.  
Entrez `0` pour quitter.

---

## Exécution des démonstrations

```bash
# Répertoire de contacts interactif
./bin/demo

# Chargement dynamique via dlopen
make demo-dl
```

---

## Analyse

```bash
# Symboles exportés de la bibliothèque
make nm-check

# Désassemblage de strutil.o
make objdump-check

# Dépendances dynamiques
ldd lib/libsysutil.so
```

---

## Nettoyage

```bash
make clean     # supprime obj/
make fclean    # supprime obj/ lib/ bin/
```