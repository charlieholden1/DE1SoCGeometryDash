#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>
#include <fcntl.h> // For O_NONBLOCK
#include <string.h> // For strlen
#include "wrappers.h"
#include "defines.h"
#include "dash.h"
#include "levels.h"
#include "font.h"
#include "faces.h"

// --- STATE-SPECIFIC PROTOTYPES ---
void handle_menu_input(int key_fd, Game *game);
void handle_playing_input(int key_fd, Game *game);
void handle_overlay_input(int key_fd, Game *game); // For dead/complete

void update_playing(Game *game);

void draw_menu(Game *game);
void draw_playing(Game *game);
void draw_death_screen(Game *game);
void draw_complete_screen(Game *game);

// --- NEW HELPER PROTOTYPES ---
void draw_scaled_pixel(int x, int y, int scale, unsigned short color);


//MAIN
int main(void){
    Game game;
    struct timespec sleep_time;
    sleep_time.tv_sec = 0;
    sleep_time.tv_nsec = 16666666; // ~60 FPS

    // Open devices
    if (!video_open() || !SW_open()) {
        printf("Failed to open video/SW devices\n");
        return 1;
    }

    // Open KEY driver with O_NONBLOCK
    int key_fd = open("/dev/KEY", O_RDONLY | O_NONBLOCK);
    if (key_fd < 0) {
        perror("Error opening /dev/KEY");
        return 1;
    }

    video_read(&game.screen_width, &game.screen_height,
               &game.char_width, &game.char_height);

    register_all_levels(&game);

    // --- FIX: Initialize progress to 0 on startup ---
    for (int i = 0; i < MAX_LEVELS; i++) {
        game.level_progress[i] = 0;
    }

    game.current_level_index = 0;
    game.game_state = STATE_MENU;

    while(1){
        // 1. Handle Input (based on state)
        handle_input(key_fd, &game);

        // 2. Update Game Logic (based on state)
        update_game(&game);

        // 3. Render Graphics (based on state)
        render_game(&game);

        // 4. Frame Limiting
        nanosleep(&sleep_time, NULL);
    }

    // Cleanup
    video_close();
    close(key_fd);
    SW_close();

    return 0;
}

// --- Top-Level Input Handler ---
void handle_input(int key_fd, Game *game) {
// ... (This function is unchanged) ...
    switch (game->game_state) {
        case STATE_MENU:
            handle_menu_input(key_fd, game);
            break;
        case STATE_PLAYING:
            handle_playing_input(key_fd, game);
            break;
        case STATE_DEAD:
        case STATE_COMPLETE:
            handle_overlay_input(key_fd, game);
            break;
    }
}

// --- Top-Level Update Handler ---
void update_game(Game *game) {
// ... (This function is unchanged) ...
    if (game->game_state == STATE_PLAYING) {
        update_playing(game);
    }
}

// --- Top-Level Render Handler ---
void render_game(Game *game) {
// ... (This function is unchanged) ...
    // video_clear(); // Don't clear here, draw_menu/draw_playing handles bg
    video_erase(); // We don't use char buffer anymore

    switch (game->game_state) {
        case STATE_MENU:
            draw_menu(game);
            break;
        case STATE_PLAYING:
            draw_playing(game);
            break;
        case STATE_DEAD:
            draw_playing(game); // Draw the game paused
            draw_death_screen(game); // Draw overlay
            break;
        case STATE_COMPLETE:
            draw_playing(game); // Draw the game paused
            draw_complete_screen(game); // Draw overlay
            break;
    }

    video_show(); // Swaps buffer and waits for V-Sync
}

void handle_menu_input(int key_fd, Game *game) {
// ... (This function is unchanged) ...
    static bool last_known_key_state[4] = {false, false, false, false};
    static bool key_was_down[4] = {false, false, false, false};

    char key_data[1];
    int bytes_read = read(key_fd, key_data, 1);

    if (bytes_read > 0) {
        last_known_key_state[0] = (key_data[0] & 0x01); // KEY0
        last_known_key_state[1] = (key_data[0] & 0x02); // KEY1
        last_known_key_state[2] = (key_data[0] & 0x04); // KEY2
        last_known_key_state[3] = (key_data[0] & 0x08); // KEY3
    }

    if (last_known_key_state[0] && !key_was_down[0]) {
        init_game(game);
        game->game_state = STATE_PLAYING;
    }
    if (last_known_key_state[1] && !key_was_down[1]) {
        game->current_level_index = (game->current_level_index + 1) % game->total_levels;
    }
    if (last_known_key_state[2] && !key_was_down[2]) {
        game->current_level_index = (game->current_level_index - 1 + game->total_levels) % game->total_levels;
    }
    for(int i=0; i<4; i++) key_was_down[i] = last_known_key_state[i];
}

void handle_playing_input(int key_fd, Game *game) {

    if (game->input_debounce_frames > 0) {
        // Timer is active. Read the key buffer just to clear it, but do nothing.
        char key_data[1];
        read(key_fd, key_data, 1);
        
        // Also ensure ship/wave don't start thrusting if key is held
        game->player.is_thrusting = false;
        game->player.is_wave_going_up = false;
        return; // Ignore all input
    }
// ... (This function is unchanged) ...
    static bool last_known_key_state = false;
    char key_data[1];
    int bytes_read = read(key_fd, key_data, 1);
    Player *p = &game->player;

    bool key0_down = false;
    bool key3_down = false;

    if (bytes_read > 0) {
        key0_down = (key_data[0] & 0x01);
        key3_down = (key_data[0] & 0x08);
        last_known_key_state = key0_down;
    }

    if (key3_down) {
        game->game_state = STATE_DEAD;
        return;
    }

    switch (p->mode) {
        case MODE_CUBE:
            if (last_known_key_state && p->is_on_ground) {
                p->y_velocity = JUMP_IMPULSE; p->is_on_ground = false;
            }
            break;
        case MODE_SHIP:
            p->is_thrusting = last_known_key_state;
            break;
        case MODE_WAVE:
            p->is_wave_going_up = last_known_key_state;
            break;
    }
}

void handle_overlay_input(int key_fd, Game *game) {
// ... (This function is unchanged) ...
    static bool last_known_key_state[4] = {false, false, false, false};
    static bool key_was_down[4] = {false, false, false, false};

    char key_data[1];
    int bytes_read = read(key_fd, key_data, 1);

    if (bytes_read > 0) {
        last_known_key_state[0] = (key_data[0] & 0x01); // KEY0
        last_known_key_state[1] = (key_data[0] & 0x02); // KEY1
    }

    if (last_known_key_state[0] && !key_was_down[0]) {
        init_game(game);
        game->game_state = STATE_PLAYING;
    }
    if (last_known_key_state[1] && !key_was_down[1]) {
        game->game_state = STATE_MENU;
    }
    for(int i=0; i<4; i++) key_was_down[i] = last_known_key_state[i];
}


// ---
// --- NEW GRAPHICS FUNCTIONS ---
// ---

void draw_scaled_pixel(int x, int y, int scale, unsigned short color) {
// ... (This function is unchanged) ...
    if (scale == 1) {
        video_pixel(x, y, color);
        return;
    }
    video_box(x, y, x + scale - 1, y + scale - 1, color);
}

void draw_string_bitmap(char* text, int x, int y, int scale, unsigned short color) {
// ... (This function is unchanged) ...
    int i, j, k;
    int char_x = x;
    int char_y = y;

    for (k = 0; k < strlen(text); k++) {
        char c = text[k];
        if (c < ' ' || c > '~') c = '?'; // Default to '?' if char not in font

        const unsigned char *glyph = FONT_5x7[c - ' '];

        // 5 columns (width)
        for (i = 0; i < 5; i++) {
            // 7 rows (height)
            for (j = 0; j < 7; j++) {
                if ((glyph[i] >> j) & 1) {
                    draw_scaled_pixel(char_x + i * scale, char_y + j * scale, scale, color);
                }
            }
        }
        char_x += (6 * scale); // 5 cols + 1 col spacing
    }
}

void draw_star(int x, int y, int scale, unsigned short color, bool filled) {
    // Draw a proper 5-pointed star pixel by pixel
    // Pattern for a 9x9 star (will be scaled)
    int s = scale;
    
    // Define the star pattern (1 = filled, 0 = empty)
    // This is a proper 5-pointed star shape
    const int pattern[9][9] = {
        {0, 0, 0, 0, 1, 0, 0, 0, 0},  // Row 0: top point
        {0, 0, 0, 1, 1, 1, 0, 0, 0},  // Row 1
        {0, 0, 1, 1, 1, 1, 1, 0, 0},  // Row 2
        {0, 0, 0, 1, 1, 1, 0, 0, 0},  // Row 3: narrow middle
        {1, 1, 1, 1, 1, 1, 1, 1, 1},  // Row 4: widest part
        {0, 1, 1, 1, 1, 1, 1, 1, 0},  // Row 5
        {0, 0, 1, 1, 0, 1, 1, 0, 0},  // Row 6: bottom points
        {0, 0, 1, 1, 0, 1, 1, 0, 0},  // Row 7
        {0, 1, 1, 0, 0, 0, 1, 1, 0}   // Row 8: tips
    };
    
    // Draw the pattern scaled up
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (pattern[row][col]) {
                // Draw a scaled pixel
                if (s == 1) {
                    video_pixel(x + col, y + row, color);
                } else {
                    video_box(x + col * s, y + row * s, 
                             x + col * s + s - 1, y + row * s + s - 1, color);
                }
            }
        }
    }
}

void draw_difficulty_face(int x, int y, int scale, DifficultyFace face) {
    
    // This new version ignores the 'scale' parameter as requested
    // and draws the 24x24 bitmap based on the face type.

    const unsigned short *bitmap_data = NULL;

    // 1. Select the correct bitmap array
    switch (face) {
        case FACE_EASY:
            bitmap_data = EASY_FACE_24x24;
            break;
        case FACE_NORMAL:
            bitmap_data = NORMAL_FACE_24x24;
            break;
        case FACE_HARD:
            bitmap_data = HARD_FACE_24x24;
            break;
        case FACE_DEMON:
            bitmap_data = DEMON_FACE_24x24;
            break;
        default:
            return; // Don't draw anything if face is unknown
    }

    // 2. Draw the selected bitmap
    for (int py = 0; py < 24; py++) {
        for (int px = 0; px < 24; px++) {
            // Get the color from our bitmap
            unsigned short color = bitmap_data[py * 24 + px];
            
            // If the color is not TRANS_COLOR, draw it.
            // Otherwise, skip it (this is transparency)
            if (color != TRANS_COLOR) {
                video_pixel(x + px, y + py, color);
            }
        }
    }
}

// ---
// --- UPDATED GAME DRAWING FUNCTIONS ---
// ---

void draw_menu(Game *game) {
    Level* current_level = &game->all_levels[game->current_level_index];

    // 1. Draw dynamic background color
    video_box(0, 0, game->screen_width - 1, game->screen_height - 1, current_level->menu_bg_color);
    video_erase(); // Clear char buffer just in case

    // 2. Draw Main Level Info Box
    video_box(40, 60, 280, 130, MENU_BOX_BLUE);

    // 3. Draw Difficulty Face
    draw_difficulty_face(55, 78, 3, current_level->difficulty_face);

    // 4. Draw Level Title (scaled up)
    draw_string_bitmap(current_level->name, 90, 80, 2, MENU_COLOR_WHITE);

    // 5. Draw Stars
    int i;
    int star_x = 90;
    int star_y = 100;
    for (i = 0; i < current_level->difficulty_stars; i++) {
        draw_star(star_x + i * 20, star_y, 2, MENU_COLOR_TITLE, true);
    }

    // 6. --- NEW: Draw Progress Bar ---
    int progress = game->level_progress[game->current_level_index];
    int bar_width_pixels = 200; // (260 - 60)
    int filled_width = (progress * bar_width_pixels) / 100;

    // Draw empty bar
    video_box(60, 150, 260, 170, MENU_FOOTER_GREY);
    // Draw filled bar
    if (filled_width > 0) {
        video_box(60, 150, 60 + filled_width, 170, MENU_PRACTICE_GREEN);
    }

    // Draw text on top
    draw_string_bitmap("Normal Mode", 110, 155, 1, MENU_COLOR_WHITE);

    // Draw percentage text
    char progress_str[8];
    sprintf(progress_str, "%d%%", progress);
    draw_string_bitmap(progress_str, 230, 155, 1, MENU_COLOR_WHITE);

    // 7. Draw Arrows
    draw_string_bitmap("<", 10, 100, 4, MENU_COLOR_WHITE);
    draw_string_bitmap(">", 300, 100, 4, MENU_COLOR_WHITE);

    // 8. Draw static footer
    video_box(0, 210, 319, 239, MENU_FOOTER_GREY);

    // 9. Draw instructions (using new font)
    draw_string_bitmap("KEY0: Play", 10, 220, 1, MENU_COLOR_WHITE);
    draw_string_bitmap("KEY1: Next", 120, 220, 1, MENU_COLOR_WHITE);
    draw_string_bitmap("KEY2: Prev", 230, 220, 1, MENU_COLOR_WHITE);
}

void draw_playing(Game *game) {
    Level* current_level = &game->all_levels[game->current_level_index];

    // 1. Draw background and ground with level-specific colors
    video_box(0, 0, SCREEN_WIDTH - 1, GROUND_Y - 1, current_level->bg_color);
    video_box(0, GROUND_Y, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, current_level->ground_color);

    // --- FIXED: Draw In-Game Progress Bar ---
    // The level is complete when player reaches level_max_x
    // Don't subtract screen_width - we want 100% at the END portal
    float max_progress = game->level_max_x;
    if (max_progress <= 0) max_progress = 1; // Avoid divide by zero
    float current_progress = game->camera_x + PLAYER_X_POS; // Player's world position
    int percent = (int)((current_progress / max_progress) * 100.0f);
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;

    // Draw the bar
    int bar_width = 250;
    int filled_width = (percent * bar_width) / 100;
    video_box(60, 5, 60 + bar_width - 1, 10, MENU_FOOTER_GREY); // Empty bar
    if (filled_width > 0) {
        video_box(60, 5, 60 + filled_width - 1, 10, MENU_PRACTICE_GREEN); // Filled bar
    }

    // Draw percentage text
    char percent_str[8];
    sprintf(percent_str, "%d%%", percent);
    draw_string_bitmap(percent_str, 280, 15, 1, MENU_COLOR_WHITE);
    // --- END FIX ---

    // 2. Draw all game objects
    draw_obstacles(game);
    draw_wave_trail(game);
    draw_player(game);

    // 3. Draw UI (Exit button)
    draw_string_bitmap("Exit (KEY3)", 5, 15, 1, MENU_COLOR_WHITE);
}

void draw_death_screen(Game *game) {
// ... (This function is unchanged) ...
    video_box(50, 80, 270, 160, OVERLAY_BG);
    draw_string_bitmap("YOU DIED!", 110, 95, 2, MENU_COLOR_WHITE);
    draw_string_bitmap("Restart (KEY0)", 80, 120, 1, MENU_COLOR_WHITE);
    draw_string_bitmap("Menu    (KEY1)", 80, 140, 1, MENU_COLOR_WHITE);
}

void draw_complete_screen(Game *game) {
// ... (This function is unchanged) ...
    video_box(50, 80, 270, 160, OVERLAY_BG);
    draw_string_bitmap("LEVEL COMPLETE!", 70, 95, 2, MENU_COLOR_WHITE);
    draw_string_bitmap("Replay (KEY0)", 80, 120, 1, MENU_COLOR_WHITE);
    draw_string_bitmap("Menu   (KEY1)", 80, 140, 1, MENU_COLOR_WHITE);
}

void reset_wave_trail(Game *game) {
// ... (This function is unchanged) ...
    float start_x = game->camera_x + game->player.x + (game->player.size / 2);
    float start_y = game->player.y + (game->player.size / 2);
    for (int i = 0; i < TRAIL_LENGTH; i++) {
        game->wave_trail[i].x = start_x;
        game->wave_trail[i].y = start_y;
    }
    game->trail_head_index = 0;
}

void init_game(Game *game){
    // Reset player state
    game->player.mode = MODE_CUBE;
    game->player.x = PLAYER_X_POS;
    game->player.y = GROUND_Y - BLOCK_SIZE;
    game->player.y_velocity = 0;
    game->player.size = BLOCK_SIZE;
    game->player.is_on_ground = true;
    game->player.is_thrusting = false;
    game->player.is_wave_going_up = false;

    game->camera_x = 0.0;

    load_level_from_file(game);

    reset_wave_trail(game);

    game->input_debounce_frames = INPUT_DEBOUNCE_DURATION;
}

//draw player (NOW WITH ALL 3 MODES)
void draw_player(Game *game) {
    Player *p = &game->player;
    int x = (int)p->x;
    // --- FIX: p.y -> p->y ---
    int y = (int)p->y;
    // --- FIX: p.size -> p->size ---
    int size = (int)p->size;

    switch (p->mode) {
        case MODE_CUBE:
            video_box(x, y, x + size - 1, y + size - 1, PLAYER_ORANGE);
            video_box(x + 3, y + 3, x + 5, y + 5, PLAYER_CYAN);
            video_box(x + 10, y + 3, x + 12, y + 5, PLAYER_CYAN);
            video_box(x + 3, y + 9, x + 12, y + 10, PLAYER_CYAN);
            video_line(x + 2, y + 2, x + size - 3, y + 2, MENU_COLOR_WHITE);
            break;
        case MODE_SHIP:
            video_box(x, y + 4, x + size - 1, y + size - 5, PLAYER_YELLOW);
            video_box(x + 4, y + 2, x + 10, y + 10, PLAYER_CYAN);
            video_box(x + 1, y + 5, x + 3, y + 9, OVERLAY_BG);
            video_line(x - 4, y + 8, x, y + 8, PLAYER_YELLOW);
            break;
        case MODE_WAVE:
            {
            int y_base = y;
            int y_height = 16;
            int x_base = x;
            int x_width = 9;
            for (int dx = 0; dx < x_width; dx++) {
                int y_top = y_base + dx;
                int y_bot = y_base + y_height - 1 - (7 * dx) / 8;
                video_line(x_base + dx, y_top, x_base + dx, y_bot, PLAYER_YELLOW);
            }
            }
            break;
    }
}

//draw obstacles (NOW WITH PORTALS)
void draw_obstacles(Game *game) {
// ... (This function is unchanged) ...
    for (int i = 0; i < game->level_length; i++) {
        Obstacle *obs = &game->level_data[i];
        int screen_x = (int)(obs->x - game->camera_x);
        int screen_y = (int)(obs->y);

        if (screen_x < -(2 * BLOCK_SIZE) || screen_x > SCREEN_WIDTH) continue;

        switch (obs->type) {
            case OBJ_BLOCK:
                video_box(screen_x, screen_y,
                          screen_x + BLOCK_SIZE - 1, screen_y + BLOCK_SIZE - 1,
                          OBJ_BLUE_DARK);
                video_line(screen_x + (BLOCK_SIZE/2), screen_y, screen_x + (BLOCK_SIZE/2), screen_y + BLOCK_SIZE - 1, OBJ_BLUE_LIGHT);
                video_line(screen_x, screen_y + (BLOCK_SIZE/2), screen_x + BLOCK_SIZE - 1, screen_y + (BLOCK_SIZE/2), OBJ_BLUE_LIGHT);
                break;
            case OBJ_SOLID_BLOCK:
                video_box(screen_x, screen_y,
                          screen_x + BLOCK_SIZE - 1, screen_y + BLOCK_SIZE - 1,
                          OVERLAY_BG);
                video_line(screen_x, screen_y, screen_x + BLOCK_SIZE - 1, screen_y, MENU_COLOR_WHITE);
                video_line(screen_x, screen_y, screen_x, screen_y + BLOCK_SIZE - 1, MENU_COLOR_WHITE);
                video_line(screen_x + BLOCK_SIZE - 1, screen_y, screen_x + BLOCK_SIZE - 1, screen_y + BLOCK_SIZE - 1, MENU_COLOR_WHITE);
                video_line(screen_x, screen_y + BLOCK_SIZE - 1, screen_x + BLOCK_SIZE - 1, screen_y + BLOCK_SIZE - 1, MENU_COLOR_WHITE);
                break;
            case OBJ_HALF_SOLID_BLOCK:
                video_box(screen_x, screen_y,
                          screen_x + BLOCK_SIZE - 1, screen_y + (BLOCK_SIZE / 2) - 1,
                          OVERLAY_BG);
                video_line(screen_x, screen_y, screen_x + BLOCK_SIZE - 1, screen_y, MENU_COLOR_WHITE);
                video_line(screen_x, screen_y, screen_x, screen_y + (BLOCK_SIZE / 2) - 1, MENU_COLOR_WHITE);
                video_line(screen_x + BLOCK_SIZE - 1, screen_y, screen_x + BLOCK_SIZE - 1, screen_y + (BLOCK_SIZE / 2) - 1, MENU_COLOR_WHITE);
                video_line(screen_x, screen_y + (BLOCK_SIZE / 2) - 1, screen_x + BLOCK_SIZE - 1, screen_y + (BLOCK_SIZE / 2) - 1, MENU_COLOR_WHITE);
                break;
            case OBJ_SPIKE:
                {
                int x_base = screen_x; int x_width = 16;
                int y_base = screen_y; int y_height = 16;
                for(int dx = 0; dx < x_width; dx++) {
                    int y_top;
                    if (dx < x_width / 2) y_top = y_base + y_height - 1 - (2 * dx);
                    else y_top = y_base + (2 * (dx - x_width / 2));
                    video_line(x_base + dx, y_top, x_base + dx, y_base + y_height - 1, OVERLAY_BG);
                }
                }
                break;
            case OBJ_REVERSE_SPIKE:
                {
                int x_base = screen_x; int x_width = 16;
                int y_base = screen_y; int y_height = 16;
                for(int dx = 0; dx < x_width; dx++) {
                    int y_bot;
                    if (dx < x_width / 2) y_bot = y_base + (2 * dx);
                    else y_bot = y_base + y_height - 1 - (2 * (dx - x_width / 2));
                    video_line(x_base + dx, y_base, x_base + dx, y_bot, OVERLAY_BG);
                }
                }
                break;
            case OBJ_FLAT_SPIKE:
                {
                int x_base = screen_x; int x_width = 16;
                int y_base = screen_y + (BLOCK_SIZE / 2);
                int y_height = (BLOCK_SIZE / 2);
                for(int dx = 0; dx < x_width; dx++) {
                    int y_top;
                    if (dx < x_width / 2) y_top = y_base + y_height - 1 - dx;
                    else y_top = y_base + (dx - x_width / 2);
                    video_line(x_base + dx, y_top, x_base + dx, y_base + y_height - 1, OVERLAY_BG);
                }
                }
                break;
            case OBJ_FLAT_REVERSE_SPIKE:
                {
                int x_base = screen_x; int x_width = 16;
                int y_base = screen_y;
                int y_height = (BLOCK_SIZE / 2);
                for(int dx = 0; dx < x_width; dx++) {
                    int y_bot;
                    if (dx < x_width / 2) y_bot = y_base + dx;
                    else y_bot = y_base + y_height - 1 - (dx - x_width / 2);
                    video_line(x_base + dx, y_base, x_base + dx, y_bot, OVERLAY_BG);
                }
                }
                break;
            case OBJ_PORTAL_SHIP:
                // Draw 3 blocks tall (one above, one at placement, one below)
                video_box(screen_x, screen_y - BLOCK_SIZE, 
                        screen_x + BLOCK_SIZE - 1, screen_y + (2*BLOCK_SIZE) - 1, 
                        PORTAL_PINK);
                video_box(screen_x + 4, screen_y - BLOCK_SIZE + 4, 
                        screen_x + BLOCK_SIZE - 5, screen_y + (2*BLOCK_SIZE) - 5, 
                        OVERLAY_BG);
                break;

            case OBJ_PORTAL_WAVE:
                // Draw 3 blocks tall
                video_box(screen_x, screen_y - BLOCK_SIZE, 
                        screen_x + BLOCK_SIZE - 1, screen_y + (2*BLOCK_SIZE) - 1, 
                        PORTAL_BLUE);
                video_box(screen_x + 4, screen_y - BLOCK_SIZE + 4, 
                        screen_x + BLOCK_SIZE - 5, screen_y + (2*BLOCK_SIZE) - 5, 
                        OVERLAY_BG);
                break;

            case OBJ_PORTAL_CUBE:
                // Draw 3 blocks tall
                video_box(screen_x, screen_y - BLOCK_SIZE, 
                        screen_x + BLOCK_SIZE - 1, screen_y + (2*BLOCK_SIZE) - 1, 
                        PORTAL_GREEN);
                video_box(screen_x + 4, screen_y - BLOCK_SIZE + 4, 
                        screen_x + BLOCK_SIZE - 5, screen_y + (2*BLOCK_SIZE) - 5, 
                        OVERLAY_BG);
                break;

            case OBJ_END_PORTAL:
                // End portal stays 4 blocks tall (2 up, 2 down)
                video_box(screen_x, screen_y - (2 * BLOCK_SIZE),
                        screen_x + BLOCK_SIZE - 1, screen_y + (2*BLOCK_SIZE) - 1,
                        MENU_COLOR_WHITE);
                video_box(screen_x + 4, screen_y - (2*BLOCK_SIZE) + 4,
                        screen_x + BLOCK_SIZE - 5, screen_y + (2*BLOCK_SIZE) - 5,
                        OVERLAY_BG);
                break;
        }
    }
}

void draw_wave_trail(Game *game) {
// ... (This function is unchanged) ...
    for (int i = 0; i < TRAIL_LENGTH - 1; i++) {

        int idx1 = (game->trail_head_index - i - 1 + TRAIL_LENGTH) % TRAIL_LENGTH;
        int idx2 = (game->trail_head_index - i - 2 + TRAIL_LENGTH) % TRAIL_LENGTH;

        TrailPoint *p1 = &game->wave_trail[idx1];
        TrailPoint *p2 = &game->wave_trail[idx2];

        int p1_screen_x = (int)(p1->x - game->camera_x);
        int p2_screen_x = (int)(p2->x - game->camera_x);

        video_line(p1_screen_x, (int)p1->y, p2_screen_x, (int)p2->y, PLAYER_YELLOW);
    }
}

//update game logic/physics
void update_playing(Game *game) {

    if (game->input_debounce_frames > 0) {
        game->input_debounce_frames--;
    }

    Player *p = &game->player;
    bool player_is_dead = false;

    // --- 1. PORTAL COLLISION (BEFORE PHYSICS) ---
    for (int i = 0; i < game->level_length; i++) {
        Obstacle *obs = &game->level_data[i];
        float obs_screen_x = obs->x - game->camera_x;
        if (obs_screen_x < -BLOCK_SIZE || obs_screen_x > SCREEN_WIDTH) {
            continue;
        }

        // Check portal collision with 3-block tall hitbox (1 above, 1 at placement, 1 below)
        bool collision = false;
        
        if (obs->type == OBJ_PORTAL_SHIP || obs->type == OBJ_PORTAL_WAVE || obs->type == OBJ_PORTAL_CUBE) {
            // 3 blocks tall: from (y - BLOCK_SIZE) to (y + 2*BLOCK_SIZE)
            collision = (p->x < obs_screen_x + BLOCK_SIZE &&
                        p->x + p->size > obs_screen_x &&
                        p->y < obs->y + (2 * BLOCK_SIZE) &&
                        p->y + p->size > obs->y - BLOCK_SIZE);
        } else if (obs->type == OBJ_END_PORTAL) {
            // End portal is 4 blocks tall
            collision = (p->x < obs_screen_x + BLOCK_SIZE &&
                        p->x + p->size > obs_screen_x &&
                        p->y < obs->y + (2 * BLOCK_SIZE) &&
                        p->y + p->size > obs->y - (2 * BLOCK_SIZE));
        }

        if (collision) {
            GameMode old_mode = p->mode;
            
            switch (obs->type) {
                case OBJ_PORTAL_SHIP: 
                    p->mode = MODE_SHIP; 
                    // Reset physics for ship mode
                    if (old_mode != MODE_SHIP) {
                        p->y_velocity = 0;
                        p->is_on_ground = false;
                    }
                    break;
                    
                case OBJ_PORTAL_WAVE: 
                    p->mode = MODE_WAVE; 
                    // Reset physics for wave mode
                    if (old_mode != MODE_WAVE) {
                        p->y_velocity = 0;
                        p->is_on_ground = false;
                        reset_wave_trail(game);
                    }
                    break;
                    
                case OBJ_PORTAL_CUBE: 
                    p->mode = MODE_CUBE; 
                    // Reset physics for cube mode
                    if (old_mode != MODE_CUBE) {
                        p->y_velocity = 0;
                        p->is_on_ground = false;
                    }
                    break;
                    
                case OBJ_END_PORTAL:
                    game->game_state = STATE_COMPLETE;
                    if (game->level_progress[game->current_level_index] < 100) {
                        game->level_progress[game->current_level_index] = 100;
                    }
                    return;
                    
                default:
                    break;
            }
            
            // If mode changed, apply the NEW mode's physics immediately
            // by breaking and continuing to the physics section below
            if (old_mode != p->mode) {
                break; // Exit portal loop and go straight to new mode's physics
            }
        }
    }

    // --- 2. PHYSICS & COLLISION (by mode) ---
    switch (p->mode) {
        case MODE_CUBE:
        {
            bool landed_on_block = false;
            p->y_velocity += GRAVITY_ACCEL; // Uses 1.4
            p->y += p->y_velocity;

            // --- BLOCK COLLISION (for landing) ---
            for (int i = 0; i < game->level_length; i++) {
                Obstacle *obs = &game->level_data[i];
                if (obs->type != OBJ_BLOCK && obs->type != OBJ_SOLID_BLOCK && obs->type != OBJ_HALF_SOLID_BLOCK) {
                    continue;
                }
                float obs_screen_x = obs->x - game->camera_x;
                if (obs_screen_x < -BLOCK_SIZE || obs_screen_x > SCREEN_WIDTH) {
                    continue;
                }

                float hbx = obs_screen_x;
                float hby = obs->y;
                float hbw = BLOCK_SIZE;
                float hbh = (obs->type == OBJ_HALF_SOLID_BLOCK) ? (BLOCK_SIZE / 2) : BLOCK_SIZE;

                bool collision = (p->x < hbx + hbw && p->x + p->size > hbx &&
                                p->y < hby + hbh && p->y + p->size > hby);

                if (collision) {
                    bool was_above = (p->y + p->size - p->y_velocity) <= hby;
                    if (p->y_velocity > 0 && was_above) {
                        p->y = hby - p->size;
                        p->y_velocity = 0;
                        landed_on_block = true;
                        break;
                    } else {
                        // Hit side or ceiling of block
                        player_is_dead = true;
                        break;
                    }
                }
            }

            // --- SPIKE COLLISION (separate loop with proper hitboxes) ---
            if (!player_is_dead) {
                for (int i = 0; i < game->level_length; i++) {
                    Obstacle *obs = &game->level_data[i];
                    if (obs->type != OBJ_SPIKE && obs->type != OBJ_REVERSE_SPIKE &&
                        obs->type != OBJ_FLAT_SPIKE && obs->type != OBJ_FLAT_REVERSE_SPIKE) {
                        continue;
                    }
                    
                    float obs_screen_x = obs->x - game->camera_x;
                    if (obs_screen_x < -BLOCK_SIZE || obs_screen_x > SCREEN_WIDTH) {
                        continue;
                    }

                    float hbx = obs_screen_x;
                    float hby = obs->y;
                    float hbw = BLOCK_SIZE;
                    float hbh = BLOCK_SIZE;

                    // Apply proper spike hitboxes
                    switch(obs->type) {
                        case OBJ_SPIKE:
                            hbx += 6; hbw = 4; hby += 4; hbh = 12; break;
                        case OBJ_REVERSE_SPIKE:
                            hbx += 6; hbw = 4; hby += 0; hbh = 12; break;
                        case OBJ_FLAT_SPIKE:
                            hby += (BLOCK_SIZE / 2) + 2; hbh = (BLOCK_SIZE / 2) - 2; hbx += 6; hbw = 4; break;
                        case OBJ_FLAT_REVERSE_SPIKE:
                            hby += 0; hbh = (BLOCK_SIZE / 2) - 2; hbx += 6; hbw = 4; break;
                        default: break;
                    }

                    bool collision = (p->x < hbx + hbw && p->x + p->size > hbx &&
                                    p->y < hby + hbh && p->y + p->size > hby);

                    if (collision) {
                        player_is_dead = true;
                        break;
                    }
                }
            }

            // Ground collision
            if (!landed_on_block) {
                if (p->y + p->size >= GROUND_Y) {
                    p->y = GROUND_Y - p->size; 
                    p->y_velocity = 0; 
                    p->is_on_ground = true;
                } else { 
                    p->is_on_ground = false; 
                }
            } else { 
                p->is_on_ground = true; 
            }
        }
        break;

        case MODE_SHIP:
            {
                if (p->is_thrusting) {
                    p->y_velocity -= SHIP_THRUST;
                } else {
                    p->y_velocity += SHIP_GRAVITY_ACCEL; // Uses 0.4
                }

                if (p->y_velocity > SHIP_MAX_SPEED) p->y_velocity = SHIP_MAX_SPEED;
                if (p->y_velocity < -SHIP_MAX_SPEED) p->y_velocity = -SHIP_MAX_SPEED;

                p->y += p->y_velocity;

                for (int i = 0; i < game->level_length; i++) {
                    Obstacle *obs = &game->level_data[i];
                    float obs_screen_x = obs->x - game->camera_x;
                    if (obs_screen_x < -BLOCK_SIZE || obs_screen_x > SCREEN_WIDTH) {
                        continue;
                    }

                    float hbx = obs_screen_x; float hby = obs->y; float hbw = BLOCK_SIZE;
                    float hbh = BLOCK_SIZE;

                    switch(obs->type) {
                        // Regular spike: 4 pixels wide, centered, ends 4 pixels from top
                        case OBJ_SPIKE:
                            hbx += 6; hbw = 4; hby += 4; hbh = 12; break;
                        
                        // Upside-down spike: 4 pixels wide, centered, ends 4 pixels from bottom
                        case OBJ_REVERSE_SPIKE:
                            hbx += 6; hbw = 4; hby += 0; hbh = 12; break;
                        
                        // Flat spike (half-height, bottom half): 4 pixels wide, ends 4 pixels from top
                        case OBJ_FLAT_SPIKE: 
                            hby += (BLOCK_SIZE / 2) + 2; hbh = (BLOCK_SIZE / 2) - 2; hbx += 6; hbw = 4; break;
                        
                        // Flat upside-down spike (half-height, top half): 4 pixels wide, ends 4 pixels from bottom
                        case OBJ_FLAT_REVERSE_SPIKE: 
                            hby += 0; hbh = (BLOCK_SIZE / 2) - 2; hbx += 6; hbw = 4; break;
                        
                        case OBJ_HALF_SOLID_BLOCK: 
                            hbh = BLOCK_SIZE / 2; break;
                        
                        default: break;
                    }

                    // --- FIX: p.size -> p->size (x2) ---
                    bool collision = (p->x < hbx + hbw && p->x + p->size > hbx &&
                                      p->y < hby + hbh && p->y + p->size > hby);

                    if (collision) {
                        if (obs->type == OBJ_SPIKE || obs->type == OBJ_REVERSE_SPIKE ||
                            obs->type == OBJ_FLAT_SPIKE || obs->type == OBJ_FLAT_REVERSE_SPIKE)
                        {
                            player_is_dead = true;
                            break;
                        }
                        else if (obs->type == OBJ_BLOCK || obs->type == OBJ_SOLID_BLOCK || obs->type == OBJ_HALF_SOLID_BLOCK) {
                            // --- FIX: p.size -> p->size ---
                            bool landed_on_top = (p->y + p->size - p->y_velocity) <= hby;
                            bool hit_bottom = (p->y - p->y_velocity) >= (hby + hbh);

                            // --- FIX: p.size -> p->size ---
                            if (landed_on_top) { p->y = hby - p->size; p->y_velocity = 0; } // Landed
                            else if (hit_bottom) { p->y = hby + hbh; p->y_velocity = 0; } // Hit ceiling
                            else { player_is_dead = true; break; } // Hit side
                        }
                    }
                }

                // --- FIX: p.size -> p->size (x2) ---
                if (p->y + p->size >= GROUND_Y) { p->y = GROUND_Y - p->size; p->y_velocity = 0; }
                if (p->y < 0) { p->y = 0; p->y_velocity = 0; }
            }
            break; // End SHIP

        case MODE_WAVE:
            {
// ... (This function is unchanged) ...
                if (p->is_wave_going_up) { p->y -= WAVE_SPEED; }
                else { p->y += WAVE_SPEED; }
                float wave_center_x = p->x + (p->size / 2);
                float wave_center_y = p->y + (p->size / 2);

                for (int i = 0; i < game->level_length; i++) {
                    Obstacle *obs = &game->level_data[i];
                    float obs_screen_x = obs->x - game->camera_x;
                    if (obs_screen_x < -BLOCK_SIZE || obs_screen_x > SCREEN_WIDTH) {
                        continue;
                    }

                    float hbx = obs_screen_x; float hby = obs->y; float hbw = BLOCK_SIZE;
                    float hbh = BLOCK_SIZE;

                    // FOR MODE_WAVE (same adjustments):
                    switch(obs->type) {
                        case OBJ_SPIKE:
                            hbx += 6; hbw = 4; hby += 4; hbh = 12; break;
                        case OBJ_REVERSE_SPIKE:
                            hbx += 6; hbw = 4; hby += 0; hbh = 12; break;
                        case OBJ_FLAT_SPIKE: 
                            hby += (BLOCK_SIZE / 2) + 2; hbh = (BLOCK_SIZE / 2) - 2; hbx += 6; hbw = 4; break;
                        case OBJ_FLAT_REVERSE_SPIKE: 
                            hby += 0; hbh = (BLOCK_SIZE / 2) - 2; hbx += 6; hbw = 4; break;
                        case OBJ_HALF_SOLID_BLOCK: 
                            hbh = BLOCK_SIZE / 2; break;
                        default: break;
                    }

                    bool collision = (wave_center_x > hbx &&
                                      wave_center_x < hbx + hbw &&
                                      wave_center_y > hby &&
                                      wave_center_y < hby + hbh);

                    if (collision && (obs->type == OBJ_SPIKE || obs->type == OBJ_REVERSE_SPIKE ||
                                     obs->type == OBJ_FLAT_SPIKE || obs->type == OBJ_FLAT_REVERSE_SPIKE ||
                                     obs->type == OBJ_BLOCK || obs->type == OBJ_SOLID_BLOCK ||
                                     obs->type == OBJ_HALF_SOLID_BLOCK))
                    {
                        player_is_dead = true;
                        break;
                    }
                }

                // --- FIX: p.size -> p->size (x2) ---
                if (p->y + p->size >= GROUND_Y) { p->y = GROUND_Y - p->size; }
                if (p->y < 0) { p->y = 0; }
            }
            break; // End WAVE
    }

portal_hit_label:

    // --- 3. Handle Death State ---
    if (player_is_dead) {
        // --- FIXED: Update progress on death ---
        float max_progress = game->level_max_x;
        if (max_progress <= 0) max_progress = 1;
        float current_progress = game->camera_x + PLAYER_X_POS;
        int percent = (int)((current_progress / max_progress) * 100.0f);
        if (percent > 100) percent = 100;

        if (percent > game->level_progress[game->current_level_index]) {
            game->level_progress[game->current_level_index] = percent;
        }

        game->game_state = STATE_DEAD;
        return;
    }

    // --- 4. Scroll the level ---
    game->camera_x += SCROLL_SPEED;

    // --- 5. Update Wave Trail ---
    float world_x = game->camera_x + p->x + (p->size / 2);
    float world_y = p->y + (p->size / 2);
    
    game->wave_trail[game->trail_head_index].x = world_x;
    game->wave_trail[game->trail_head_index].y = world_y;
    game->trail_head_index = (game->trail_head_index + 1) % TRAIL_LENGTH;
}