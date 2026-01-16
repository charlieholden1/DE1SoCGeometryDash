#ifndef FACES_H
#define FACES_H

// This file contains 24x24 bitmap data for Geometry Dash difficulty faces.
// It requires color definitions from dash.h (like TRANS_COLOR, OVERLAY_BG, etc.)

// --- Color Palette Macros (local to this file) ---
#define T_ TRANS_COLOR
#define B_ OVERLAY_BG
#define W_ MENU_COLOR_WHITE
#define G_ MENU_FOOTER_GREY

// Easy Face
#define E_ FACE_COLOR_EASY
#define e_ FACE_COLOR_EASY_DARK
#define P_ FACE_COLOR_TONGUE

static const unsigned short EASY_FACE_24x24[24 * 24] = {
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, e_, e_, e_, T_, T_, T_, T_, T_, T_, e_, e_, e_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, e_, E_, E_, E_, e_, T_, T_, T_, T_, e_, E_, E_, E_, e_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, e_, E_, E_, E_, E_, E_, e_, T_, T_, e_, E_, E_, E_, E_, E_, e_, T_, T_, T_, T_, T_,
    T_, T_, T_, e_, E_, E_, B_, B_, E_, E_, e_, T_, e_, E_, E_, B_, B_, E_, E_, e_, T_, T_, T_, T_,
    T_, T_, T_, e_, E_, E_, B_, W_, B_, E_, E_, e_, E_, E_, B_, W_, B_, E_, E_, e_, T_, T_, T_, T_,
    T_, T_, e_, E_, E_, E_, B_, B_, E_, E_, E_, E_, E_, E_, E_, B_, B_, E_, E_, E_, e_, T_, T_, T_,
    T_, T_, e_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, e_, T_, T_, T_,
    T_, T_, e_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, e_, T_, T_, T_,
    T_, e_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, e_, T_, T_,
    T_, e_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, e_, T_, T_,
    T_, e_, E_, E_, E_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, E_, E_, E_, E_, e_, T_, T_,
    T_, e_, E_, E_, E_, B_, P_, P_, P_, P_, P_, P_, P_, P_, P_, P_, B_, E_, E_, E_, E_, e_, T_, T_,
    T_, e_, E_, E_, E_, B_, P_, P_, P_, P_, P_, P_, P_, P_, P_, P_, B_, E_, E_, E_, E_, e_, T_, T_,
    T_, T_, e_, E_, E_, B_, B_, P_, P_, P_, P_, P_, P_, P_, P_, B_, B_, E_, E_, E_, e_, T_, T_, T_,
    T_, T_, e_, E_, E_, E_, B_, B_, P_, P_, P_, P_, P_, P_, B_, B_, E_, E_, E_, E_, e_, T_, T_, T_,
    T_, T_, T_, e_, E_, E_, E_, B_, B_, B_, B_, B_, B_, B_, B_, E_, E_, E_, E_, e_, T_, T_, T_, T_,
    T_, T_, T_, T_, e_, E_, E_, E_, B_, B_, B_, B_, B_, B_, E_, E_, E_, E_, e_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, e_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, E_, e_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, e_, E_, E_, E_, E_, E_, E_, E_, E_, e_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, e_, e_, e_, e_, e_, e_, e_, e_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_
};
#undef E_
#undef e_
#undef P_

// Normal Face
#define N_ FACE_COLOR_HARD_GREEN
#define n_ FACE_COLOR_HARD_GREEN_DARK

static const unsigned short HARD_FACE_24x24[24 * 24] = {
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, B_, B_, B_, T_, T_, T_, T_, T_, T_, B_, B_, B_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, B_, N_, N_, N_, B_, T_, T_, T_, T_, B_, N_, N_, N_, B_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, B_, N_, N_, N_, N_, N_, B_, T_, T_, B_, N_, N_, N_, N_, N_, B_, T_, T_, T_, T_, T_,
    T_, T_, T_, B_, N_, N_, B_, B_, N_, N_, B_, T_, B_, N_, N_, B_, B_, N_, N_, B_, T_, T_, T_, T_,
    T_, T_, T_, B_, N_, N_, B_, W_, B_, N_, N_, B_, N_, N_, B_, W_, B_, N_, N_, B_, T_, T_, T_, T_,
    T_, T_, B_, N_, N_, N_, B_, B_, N_, N_, N_, N_, N_, N_, N_, B_, B_, N_, N_, N_, B_, T_, T_, T_,
    T_, T_, B_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, B_, T_, T_, T_,
    T_, T_, B_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, B_, T_, T_, T_,
    T_, B_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, B_, T_, T_,
    T_, B_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, B_, T_, T_,
    T_, B_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, B_, T_, T_,
    T_, B_, n_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, B_, T_, T_,
    T_, B_, n_, n_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, N_, n_, B_, T_, T_,
    T_, T_, B_, n_, n_, N_, N_, B_, B_, B_, B_, B_, B_, B_, B_, B_, N_, N_, n_, n_, B_, T_, T_, T_,
    T_, T_, B_, n_, n_, n_, N_, B_, B_, B_, B_, B_, B_, B_, B_, B_, N_, n_, n_, n_, B_, T_, T_, T_,
    T_, T_, T_, B_, n_, n_, n_, N_, N_, N_, N_, N_, N_, N_, N_, N_, n_, n_, n_, B_, T_, T_, T_, T_,
    T_, T_, T_, T_, B_, n_, n_, n_, n_, n_, n_, n_, n_, n_, n_, n_, n_, n_, B_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, B_, n_, n_, n_, n_, n_, n_, n_, n_, n_, n_, B_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, B_, n_, n_, n_, n_, n_, n_, n_, B_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, B_, B_, B_, B_, B_, B_, B_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_
};
#undef N_
#undef n_

// Hard Face
#define H_ FACE_COLOR_NORMAL
#define h_ FACE_COLOR_NORMAL_DARK

static const unsigned short NORMAL_FACE_24x24[24 * 24] = {
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, B_, B_, B_, T_, T_, T_, T_, T_, T_, B_, B_, B_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, B_, H_, H_, H_, B_, T_, T_, T_, T_, B_, H_, H_, H_, B_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, B_, H_, H_, H_, H_, H_, B_, T_, T_, B_, H_, H_, H_, H_, H_, B_, T_, T_, T_, T_, T_,
    T_, T_, T_, B_, H_, H_, B_, B_, H_, H_, B_, T_, B_, H_, H_, B_, B_, H_, H_, B_, T_, T_, T_, T_,
    T_, T_, T_, B_, H_, H_, B_, W_, B_, H_, H_, B_, H_, H_, B_, W_, B_, H_, H_, B_, T_, T_, T_, T_,
    T_, T_, B_, H_, H_, H_, B_, B_, H_, H_, H_, H_, H_, H_, H_, B_, B_, H_, H_, H_, B_, T_, T_, T_,
    T_, T_, B_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, B_, T_, T_, T_,
    T_, T_, B_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, B_, T_, T_, T_,
    T_, B_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, B_, T_, T_,
    T_, B_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, B_, T_, T_,
    T_, B_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, B_, T_, T_,
    T_, B_, h_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, H_, B_, T_, T_,
    T_, B_, h_, h_, H_, H_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, H_, H_, H_, H_, h_, B_, T_, T_,
    T_, T_, B_, h_, h_, H_, H_, B_, H_, H_, H_, H_, H_, H_, B_, H_, H_, H_, h_, h_, B_, T_, T_, T_,
    T_, T_, B_, h_, h_, h_, H_, B_, H_, H_, H_, H_, H_, H_, B_, H_, H_, h_, h_, h_, B_, T_, T_, T_,
    T_, T_, T_, B_, h_, h_, h_, H_, B_, H_, H_, H_, H_, B_, H_, H_, h_, h_, h_, B_, T_, T_, T_, T_,
    T_, T_, T_, T_, B_, h_, h_, h_, B_, B_, B_, B_, B_, B_, B_, h_, h_, h_, B_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, B_, h_, h_, h_, h_, h_, h_, h_, h_, h_, h_, B_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, B_, h_, h_, h_, h_, h_, h_, h_, B_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, B_, B_, B_, B_, B_, B_, B_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_
};
#undef H_
#undef h_

// Demon Face
#define D_ FACE_COLOR_DEMON
#define d_ FACE_COLOR_DEMON_DARK
#define Y_ MENU_COLOR_TITLE
#define O_ PLAYER_ORANGE

static const unsigned short DEMON_FACE_24x24[24 * 24] = {
    T_, T_, T_, T_, T_, T_, W_, W_, T_, T_, T_, T_, T_, T_, T_, T_, W_, W_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, W_, W_, G_, G_, T_, T_, T_, T_, T_, T_, T_, T_, G_, G_, W_, W_, T_, T_, T_, T_,
    T_, T_, T_, W_, G_, G_, D_, D_, D_, D_, D_, D_, D_, D_, D_, D_, G_, G_, W_, T_, T_, T_, T_, T_,
    T_, T_, W_, G_, G_, D_, D_, D_, D_, d_, D_, D_, D_, D_, d_, D_, D_, G_, G_, W_, T_, T_, T_, T_,
    T_, T_, W_, G_, D_, D_, D_, D_, D_, d_, d_, D_, D_, d_, d_, D_, D_, D_, G_, W_, T_, T_, T_, T_,
    T_, T_, W_, G_, D_, D_, D_, D_, D_, d_, d_, D_, D_, d_, d_, D_, D_, D_, G_, W_, T_, T_, T_, T_,
    T_, W_, G_, G_, D_, D_, D_, D_, D_, D_, D_, D_, D_, D_, D_, D_, D_, D_, G_, G_, W_, T_, T_, T_,
    T_, W_, G_, D_, D_, D_, Y_, Y_, B_, B_, D_, D_, B_, B_, Y_, Y_, D_, D_, D_, G_, W_, T_, T_, T_,
    T_, W_, G_, D_, D_, D_, Y_, O_, B_, B_, D_, D_, B_, B_, O_, Y_, D_, D_, D_, G_, W_, T_, T_, T_,
    T_, W_, G_, D_, D_, D_, Y_, O_, O_, B_, B_, B_, B_, O_, O_, Y_, D_, D_, D_, G_, W_, T_, T_, T_,
    T_, T_, D_, D_, D_, D_, D_, Y_, B_, B_, B_, B_, B_, B_, Y_, D_, D_, D_, D_, D_, T_, T_, T_, T_,
    T_, T_, D_, D_, D_, D_, D_, D_, B_, B_, B_, B_, B_, B_, D_, D_, D_, D_, D_, D_, T_, T_, T_, T_,
    T_, T_, D_, D_, D_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, D_, D_, D_, T_, T_, T_, T_,
    T_, T_, D_, D_, B_, B_, W_, B_, W_, B_, W_, B_, W_, B_, W_, B_, B_, B_, D_, D_, T_, T_, T_, T_,
    T_, T_, D_, D_, B_, B_, B_, W_, B_, W_, B_, W_, B_, W_, B_, W_, B_, B_, D_, D_, T_, T_, T_, T_,
    T_, T_, D_, D_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, D_, D_, T_, T_, T_, T_,
    T_, T_, W_, G_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, G_, W_, T_, T_, T_, T_,
    T_, T_, W_, G_, G_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, G_, G_, W_, T_, T_, T_, T_,
    T_, T_, T_, W_, G_, G_, B_, B_, B_, B_, B_, B_, B_, B_, B_, B_, G_, G_, W_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, W_, G_, G_, B_, B_, B_, B_, B_, B_, B_, G_, G_, W_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, W_, G_, G_, G_, G_, G_, G_, G_, G_, G_, W_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, W_, W_, W_, W_, W_, W_, W_, W_, W_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_,
    T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_, T_
};
#undef D_
#undef d_
#undef Y_
#undef O_

// --- Undefine all local macros ---
#undef T_
#undef B_
#undef W_
#undef G_

#endif // FACES_H