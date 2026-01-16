#ifndef DASH_H
#define DASH_H

#include <stdbool.h>

// --- Constants ---
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define BLOCK_SIZE 16
#define TRAIL_LENGTH 40
#define MAX_LEVELS 10

//define ground height
#define GROUND_Y (SCREEN_HEIGHT - (2 * BLOCK_SIZE))
//keep player same horizontal spot
#define PLAYER_X_POS 50

/* ****************
level color schemes (16-bit 5-6-5 for DE1-SoC)
**************** */
#define LEVEL_1_GROUND 0x1876
#define LEVEL_1_BACKGROUND 0x497f
#define MENU_COLOR_TITLE 0xFFE0 // Yellow
#define MENU_COLOR_TEXT 0xFFFF // White
#define MENU_COLOR_SELECTED 0xF81F // Pink
#define OVERLAY_BG 0x0000 // Black
#define MENU_COLOR_WHITE 0xFFFF

// --- NEW 16-BIT DE1-SoC COLORS (for new menu) ---
#define MENU_BG_BLUE 0x001B           // A dark blue
#define MENU_BG_PURPLE 0x5819         // A dark purple
#define MENU_BOX_BLUE 0x0013          // Very dark blue for info box
#define MENU_PRACTICE_GREEN 0x07E0    // Bright Green
#define MENU_PRACTICE_CYAN 0x07FF     // Bright Cyan
#define MENU_FOOTER_GREY 0x4208       // Dark grey for footer

// --- NEW/RENAMED Difficulty Face Colors (16-bit) ---
#define MENU_FOOTER_GREY 0x4208       // Dark grey for footer
#define FACE_COLOR_EASY 0x05BF        // Bright Blue
#define FACE_COLOR_EASY_DARK 0x02CD   // Darker Blue
#define FACE_COLOR_TONGUE 0xF94D      // Tongue Pink

#define FACE_COLOR_HARD_GREEN 0xFFE0      // Yellow (already exists)
#define FACE_COLOR_HARD_GREEN_DARK 0xFB80  // Orange/Dark Yellow

#define FACE_COLOR_NORMAL 0x07E0  // Bright Green (same as MENU_PRACTICE_GREEN)
#define FACE_COLOR_NORMAL_DARK 0x03E0 // Darker Green

#define FACE_COLOR_DEMON 0xF800       // Red (was FACE_COLOR_HARD)
#define FACE_COLOR_DEMON_DARK 0x7800  // Dark Red (was FACE_COLOR_HARD_DARK)

#define TRANS_COLOR 0x0001

// --- Player Colors (16-bit) ---
// (Centralizing from dash.c)
#define PLAYER_ORANGE 0xFC00
#define PLAYER_CYAN 0x07FF
#define PLAYER_YELLOW 0xFFE0
#define OBJ_BLUE_DARK 0x0013
#define OBJ_BLUE_LIGHT 0x02BF
#define PORTAL_PINK 0xF81F
#define PORTAL_BLUE 0x051F
#define PORTAL_GREEN 0x07E0


// --- Physics ---
#define GRAVITY_ACCEL 1.4        // FIX: Restored original cube gravity
#define SHIP_GRAVITY_ACCEL 0.4   // FIX: New, softer gravity just for ship
#define JUMP_IMPULSE -11
#define SCROLL_SPEED 5.0
#define SHIP_THRUST 0.5
#define SHIP_MAX_SPEED 5.0
#define WAVE_SPEED 5.0
#define INPUT_DEBOUNCE_DURATION 10

// --- Grid Macros ---
#define GRID_X(n) ((n) * BLOCK_SIZE)
#define GRID_Y(n) (GROUND_Y - ((n) * BLOCK_SIZE))


// --- Type Definitions ---
typedef enum {
    MODE_CUBE,
    MODE_SHIP,
    MODE_WAVE
} GameMode;

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_DEAD,
    STATE_COMPLETE
} GameState;

typedef enum {
    OBJ_BLOCK,
    OBJ_SOLID_BLOCK,
    OBJ_HALF_SOLID_BLOCK,
    OBJ_SPIKE,
    OBJ_REVERSE_SPIKE,
    OBJ_FLAT_SPIKE,
    OBJ_FLAT_REVERSE_SPIKE,
    OBJ_PORTAL_SHIP,
    OBJ_PORTAL_WAVE,
    OBJ_PORTAL_CUBE,
    OBJ_END_PORTAL
} ObjectType;

// --- UPDATED Difficulty Enum ---
typedef enum {
    FACE_EASY,    // Was FACE_SMILEY
    FACE_NORMAL,
    FACE_HARD,    // New Green Face
    FACE_DEMON    // Was FACE_HARD
} DifficultyFace;


typedef struct {
    float x; // World X-coordinate
    float y; // Screen Y-coordinate
} TrailPoint;

typedef struct {
    ObjectType type;
    float x; // World position (not screen position)
    float y; // Top-left Y coordinate
} Obstacle;

//Player
typedef struct {
    GameMode mode;
    float x, y;
    float y_velocity;
    float size;
    bool is_on_ground;
    bool is_thrusting;
    bool is_wave_going_up;
} Player;

typedef struct Game Game;

// --- UPDATED Level Struct ---
typedef struct {
    char name[50];
    char filename[50];

    // --- NEW FIELDS ---
    int difficulty_stars;
    DifficultyFace difficulty_face;
    unsigned short bg_color;
    unsigned short ground_color;
    unsigned short menu_bg_color; // (Using 16-bit color for this)

} Level;

struct Game {
    Player player;
    GameState game_state;
    int screen_width, screen_height;
    int char_width, char_height;
    float camera_x;

    Obstacle level_data[2560];
    int level_length;
    int level_progress[MAX_LEVELS];
    float level_max_x;

    TrailPoint wave_trail[TRAIL_LENGTH];
    int trail_head_index;

    Level all_levels[MAX_LEVELS];
    int total_levels;
    int current_level_index;
    
    int input_debounce_frames; // <-- ADD THIS LINE
};

// --- Function Prototypes ---

// From dash.c
void render_game(Game *game);
void init_game(Game *game);
void draw_player(Game *game);
void draw_obstacles(Game *game);
void handle_input(int key_fd, Game *game);
void update_game(Game *game);
void draw_wave_trail(Game *game);
void reset_wave_trail(Game *game);

// --- NEW Drawing Function Prototypes ---
void draw_string_bitmap(char* text, int x, int y, int scale, unsigned short color);
void draw_difficulty_face(int x, int y, int scale, DifficultyFace face);
void draw_star(int x, int y, int scale, unsigned short color, bool filled);

// From levels.c
void register_all_levels(Game *game);
void load_level_from_file(Game *game); // Make sure this is prototyped

#endif // DASH_H