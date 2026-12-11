/*
 * Game of Life — affichage et saisies
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "display.h"
#include "settings.h"

void printGrid(Cell **grid, int generation)
{
    const Settings *settings = getSettings();

    printf("\n=== Génération %d ===\n", generation);
    for (int i = 0; i < GRID_SIZE; i++)
    {
        for (int j = 0; j < GRID_SIZE; j++)
        {
            printf("%c ", grid[i][j].status == ALIVE ? settings->alive : settings->dead);
        }
        printf("\n");
    }
}

void printMenu(void)
{
    printf("\n");
    printf("1 - Génération suivante\n");
    printf("5 - Paramètres\n");
    printf("3 - Sauvegarder la grille\n");
    printf("0 - Quitter\n");
}

int askInt(const char *question)
{
    char buffer[64];
    char *end;

    while (1)
    {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            /* Fin de l'entrée (Ctrl+D) : on considère que l'utilisateur quitte */
            return 0;
        }
        buffer[strcspn(buffer, "\n")] = '\0';

        long value = strtol(buffer, &end, 10);
        if (end != buffer && *end == '\0')
        {
            return (int)value;
        }
        printf("Saisie invalide, veuillez entrer un nombre.\n");
    }
}

char askChar(const char *question, char fallback)
{
    char buffer[64];

    while (1)
    {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            return fallback;
        }
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) == 1)
        {
            return buffer[0];
        }
        printf("Saisie invalide, veuillez entrer un seul caractère.\n");
    }
}