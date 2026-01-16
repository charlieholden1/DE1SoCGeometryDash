#ifndef LEVELS_H
#define LEVELS_H

#include "dash.h" // Needs to know the 'Game' struct

// This one function registers all levels with the menu system
void register_all_levels(Game *game);
void load_level_from_file(Game *game);

#endif // LEVELS_H