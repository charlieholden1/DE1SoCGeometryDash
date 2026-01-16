#include "levels.h"
#include <string.h>
#include <stdio.h>

// This is where you add levels to the game
void register_all_levels(Game *game) {
    game->total_levels = 0; // Start count at 0
    int i = 0;

    strcpy(game->all_levels[i].name, "Stereo Madness");
    strcpy(game->all_levels[i].filename, "level1.txt");
    game->all_levels[i].difficulty_stars = 1;
    game->all_levels[i].difficulty_face = FACE_EASY; // <-- UPDATED
    game->all_levels[i].menu_bg_color = MENU_BG_BLUE; 
    game->all_levels[i].bg_color = LEVEL_1_BACKGROUND; 
    game->all_levels[i].ground_color = LEVEL_1_GROUND; 
    i++;

    strcpy(game->all_levels[i].name, "Triple Trial");
    strcpy(game->all_levels[i].filename, "level2.txt");
    game->all_levels[i].difficulty_stars = 2;
    game->all_levels[i].difficulty_face = FACE_NORMAL; // <-- UPDATED
    game->all_levels[i].menu_bg_color = MENU_BG_PURPLE; 
    game->all_levels[i].bg_color = MENU_BG_PURPLE; 
    game->all_levels[i].ground_color = LEVEL_1_GROUND; 
    i++;

    strcpy(game->all_levels[i].name, "Wave Intro");
    strcpy(game->all_levels[i].filename, "level3.txt");
    game->all_levels[i].difficulty_stars = 5;
    game->all_levels[i].difficulty_face = FACE_HARD; // <-- UPDATED
    game->all_levels[i].menu_bg_color = MENU_BG_BLUE; 
    game->all_levels[i].bg_color = LEVEL_1_BACKGROUND; 
    game->all_levels[i].ground_color = LEVEL_1_GROUND; 
    i++;

    // --- NEW: Example of a Demon level ---
    strcpy(game->all_levels[i].name, "Wave Attack");
    strcpy(game->all_levels[i].filename, "level4.txt");
    game->all_levels[i].difficulty_stars = 10;
    game->all_levels[i].difficulty_face = FACE_DEMON; // <-- NEW
    game->all_levels[i].menu_bg_color = MENU_BG_BLUE; // Darker bg
    game->all_levels[i].bg_color = MENU_BG_PURPLE; 
    game->all_levels[i].ground_color = LEVEL_1_GROUND; 
    i++;

    strcpy(game->all_levels[i].name, "Ship challenge");
    strcpy(game->all_levels[i].filename, "level5.txt");
    game->all_levels[i].difficulty_stars = 10;
    game->all_levels[i].difficulty_face = FACE_DEMON; // <-- NEW
    game->all_levels[i].menu_bg_color = PLAYER_ORANGE; // Darker bg
    game->all_levels[i].bg_color = MENU_BOX_BLUE; 
    game->all_levels[i].ground_color = LEVEL_1_GROUND; 
    i++;

    strcpy(game->all_levels[i].name, "Sigma Factory");
    strcpy(game->all_levels[i].filename, "level6.txt");
    game->all_levels[i].difficulty_stars = 6;
    game->all_levels[i].difficulty_face = FACE_HARD; // <-- NEW
    game->all_levels[i].menu_bg_color = PORTAL_PINK; // Darker bg
    game->all_levels[i].bg_color = MENU_BG_PURPLE; 
    game->all_levels[i].ground_color = LEVEL_1_GROUND; 
    i++;

    game->total_levels = i; // Set the final count
}

void load_level_from_file(Game *game) {
    char* filename = game->all_levels[game->current_level_index].filename;
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Error opening level file");
        game->level_length = 0;
        game->level_max_x = 0;
        return;
    }

    char line_buffer[2048]; // Max level width
    int obstacle_index = 0;
    float end_portal_x = 0; // NEW: Track END portal position

    // We start drawing from the top of the file
    int grid_y = 15;

    // Read one line at a time
    while (fgets(line_buffer, sizeof(line_buffer), file)) {
        int line_len = strlen(line_buffer);

        // Loop through every character in that line
        for (int grid_x = 0; grid_x < line_len; grid_x++) {
            char c = line_buffer[grid_x];

            // Check if it's an object we recognize
            if (c == '-' || c == '\n' || c == '\r' || c == ' ') {
                continue; // Skip empty space
            }

            // --- Add the object to our game ---
            game->level_data[obstacle_index].x = GRID_X(grid_x);
            game->level_data[obstacle_index].y = GRID_Y(grid_y);

            switch (c) {
                case 'S': game->level_data[obstacle_index].type = OBJ_SPIKE; break;
                case 'B': game->level_data[obstacle_index].type = OBJ_SOLID_BLOCK; break;
                case 'H': game->level_data[obstacle_index].type = OBJ_HALF_SOLID_BLOCK; break;
                case '^': game->level_data[obstacle_index].type = OBJ_REVERSE_SPIKE; break;
                case 'f': game->level_data[obstacle_index].type = OBJ_FLAT_SPIKE; break;
                case 'r': game->level_data[obstacle_index].type = OBJ_FLAT_REVERSE_SPIKE; break;
                case 'p': game->level_data[obstacle_index].type = OBJ_PORTAL_SHIP; break;
                case 'w': game->level_data[obstacle_index].type = OBJ_PORTAL_WAVE; break;
                case 'c': game->level_data[obstacle_index].type = OBJ_PORTAL_CUBE; break;
                case 'E': 
                    game->level_data[obstacle_index].type = OBJ_END_PORTAL; 
                    end_portal_x = GRID_X(grid_x); // Track END portal position
                    break;
                default:
                    // Unknown character, skip incrementing
                    continue;
            }

            obstacle_index++; // Go to the next obstacle slot

            if(obstacle_index >= 2560) { // Safety check
                 printf("Warning: Level file too large!\n");
                 goto done_loading; // Break out of all loops
            }
        }

        grid_y--; // Move one grid row down
        if (grid_y < 1) break; // Don't draw below the ground
    }

done_loading:
    game->level_length = obstacle_index;
    
    // NEW: Set level_max_x to the END portal position (or fallback to rightmost obstacle)
    if (end_portal_x > 0) {
        game->level_max_x = end_portal_x;
    } else {
        // Fallback: find rightmost obstacle
        game->level_max_x = 0;
        for (int i = 0; i < game->level_length; i++) {
            if (game->level_data[i].x > game->level_max_x) {
                game->level_max_x = game->level_data[i].x;
            }
        }
    }
    
    fclose(file);
    printf("Loaded level '%s' with %d objects, end at %.0f pixels.\n", 
           filename, game->level_length, game->level_max_x);
}