/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "grid.h"
#include "file.h"
#include "rules.h"
#include "display.h"
#include "settings.h"

static void newGridWithDensity(Cell ***grid, int *generation)
{
    int density = askInt("Densité (0 à 100) : ");
    while (density < 0 || density > 100)
    {
        density = askInt("Densité (0 à 100) : ");
    }

    Cell **newGrid = createRandomGrid();
    if (newGrid == NULL)
    {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return;
    }

    getSettings()->density = density;
    for (int i = 0; i < GRID_SIZE; i++)
    {
        for (int j = 0; j < GRID_SIZE; j++)
        {
            newGrid[i][j].status = rand() % 100 < density ? ALIVE : DEAD;
        }
    }

    freeGrid(*grid);
    *grid = newGrid;
    *generation = 0;
    printGrid(*grid, *generation);
}

static void settingsMenu(Cell ***grid, int *generation)
{
    Settings *settings = getSettings();
    int option = -1;

    while (option != 0)
    {
        printf("\n1 - Changer les symboles\n");
        printf("2 - Nouvelle grille aléatoire (densité au choix)\n");
        printf("3 - Activer / désactiver les bords toriques\n");
        printf("0 - Retour\n");
        option = askInt("Votre choix : ");

        switch (option)
        {
        case 0:
            break;
        case 1:
            settings->alive = askChar("Symbole vivant : ", settings->alive);
            settings->dead = askChar("Symbole mort : ", settings->dead);
            printGrid(*grid, *generation);
            break;
        case 2:
            newGridWithDensity(grid, generation);
            break;
        case 3:
            settings->toroidal = !settings->toroidal;
            printf("Bords toriques %s.\n", settings->toroidal ? "activés" : "désactivés");
            break;
        default:
            printf("Option inconnue.\n");
            break;
        }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL)
    {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0)
    {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option)
        {
        case 0:
            printf("Au revoir !\n");
            break;
        case 1:
            if (nextGeneration(grid) != 0)
            {
                fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                option = 0;
                break;
            }
            generation++;
            printGrid(grid, generation);
            break;
        case 3:
        {
            char name[64];
            printf("Nom de la sauvegarde : ");
            if (fgets(name, sizeof(name), stdin) == NULL)
            {
                option = 0;
                break;
            }
            name[strcspn(name, "\n")] = '\0';

            if (saveGrid(grid, name) == 0)
            {
                printf("Grille sauvegardée dans %s/%s.txt\n", SAVE_DIR, name);
            }
            else
            {
                printf("Erreur : impossible de sauvegarder la grille.\n");
            }
            break;
        }
        case 5:
            settingsMenu(&grid, &generation);
            break;
        default:
            printf("Option inconnue.\n");
            break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}