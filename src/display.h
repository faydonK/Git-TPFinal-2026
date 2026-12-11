#ifndef DISPLAY_H
#define DISPLAY_H

#include "grid.h"

/* Affiche le numéro de génération puis la grille. */
void printGrid(Cell **grid, int generation);

/* Affiche le menu principal. */
void printMenu(void);

/* Pose une question et lit un entier au clavier (redemande tant que la saisie est invalide). */
int askInt(const char *question);

/* Pose une question et lit un seul caractère (fallback si fin de l'entrée). */
char askChar(const char *question, char fallback);

#endif