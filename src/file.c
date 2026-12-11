/*
 * Game of Life — sauvegarde et chargement de grilles
 */

#include <stdio.h>
#include <string.h>
#include "file.h"

/* Un nom valide est non vide et ne contient aucun séparateur de chemin. */
static int isValidName(const char *name)
{
    if (name == NULL || name[0] == '\0') {
        return 0;
    }
    return strpbrk(name, "/\\") == NULL;
}

int saveGrid(Cell **grid, const char *name)
{
    if (!isValidName(name)) {
        return -1;
    }

    char path[256];
    int written = snprintf(path, sizeof(path), "%s/%s.txt", SAVE_DIR, name);
    if (written < 0 || (size_t) written >= sizeof(path)) {
        return -1;
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            fputc(grid[i][j].status == ALIVE ? 'X' : '.', file);
        }
        fputc('\n', file);
    }

    /* fclose peut échouer à vider le tampon : on le vérifie aussi */
    int hasError = ferror(file);
    if (fclose(file) != 0 || hasError) {
        return -1;
    }
    return 0;
}

Cell **loadGrid(const char *path)
{
    if (path == NULL || path[0] == '\0') {
        return NULL;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return NULL;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fclose(file);
        return NULL;
    }

    /* Place pour GRID_SIZE caractères, un '\r' éventuel, le '\n' et '\0' */
    char line[GRID_SIZE + 3];

    for (int i = 0; i < GRID_SIZE; i++) {
        if (fgets(line, sizeof(line), file) == NULL
            || strcspn(line, "\r\n") != GRID_SIZE) {
            /* fichier trop court, ligne trop courte ou trop longue */
            fclose(file);
            freeGrid(grid);
            return NULL;
        }

        for (int j = 0; j < GRID_SIZE; j++) {
            if (line[j] == 'X') {
                grid[i][j].status = ALIVE;
            } else if (line[j] == '.') {
                grid[i][j].status = DEAD;
            } else {
                /* caractère inconnu */
                fclose(file);
                freeGrid(grid);
                return NULL;
            }
        }
    }

    /* Rien d'autre que des fins de ligne ne doit suivre la dernière ligne */
    int c;
    while ((c = fgetc(file)) != EOF) {
        if (c != '\n' && c != '\r') {
            fclose(file);
            freeGrid(grid);
            return NULL;
        }
    }

    fclose(file);
    return grid;
}
