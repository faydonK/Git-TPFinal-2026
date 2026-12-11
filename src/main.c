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

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 3: {
                char name[64];
                printf("Nom de la sauvegarde : ");
                if (fgets(name, sizeof(name), stdin) == NULL) {
                    option = 0;
                    break;
                }
                name[strcspn(name, "\n")] = '\0';

                if (saveGrid(grid, name) == 0) {
                    printf("Grille sauvegardée dans %s/%s.txt\n", SAVE_DIR, name);
                } else {
                    printf("Erreur : impossible de sauvegarder la grille.\n");
                }
                break;
            }
            case 4: {
                char path[256];
                printf("Chemin du fichier à charger : ");
                if (fgets(path, sizeof(path), stdin) == NULL) {
                    option = 0;
                    break;
                }
                path[strcspn(path, "\n")] = '\0';

                Cell **loaded = loadGrid(path);
                if (loaded == NULL) {
                    printf("Erreur : fichier introuvable ou invalide, grille conservée.\n");
                    break;
                }

                /* La grille chargée remplace l'ancienne, qui est libérée */
                freeGrid(grid);
                grid = loaded;
                generation = 0;
                printGrid(grid, generation);
                break;
            }
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
