#include "settings.h"

Settings *getSettings(void)
{
    static Settings settings = {'X', '.', 50, 0};
    return &settings;
}