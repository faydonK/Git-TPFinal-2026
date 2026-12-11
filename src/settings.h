#ifndef SETTINGS_H
#define SETTINGS_H

typedef struct
{
    char alive;   /* symbole d'une cellule vivante */
    char dead;    /* symbole d'une cellule morte */
    int density;  /* pourcentage de cellules vivantes, 0 à 100 */
    int toroidal; /* 0 : désactivé, 1 : activé */
} Settings;

Settings *getSettings(void);

#endif