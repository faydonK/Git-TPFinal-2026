#ifndef FILE_H
#define FILE_H

#include "grid.h"

#define SAVE_DIR "saves"

/*
 * Sauvegarde la grille dans saves/<name>.txt
 * (GRID_SIZE lignes de GRID_SIZE caractères : 'X' vivante, '.' morte).
 * Retourne 0 si OK, -1 si le nom est invalide ou si l'écriture échoue.
 */
int saveGrid(Cell **grid, const char *name);

/*
 * Charge une grille depuis le fichier `path`.
 * Retourne une nouvelle grille allouée, ou NULL si le fichier est introuvable
 * ou invalide (mauvaise taille, caractère inconnu) ou si l'allocation échoue.
 */
Cell **loadGrid(const char *path);

#endif
