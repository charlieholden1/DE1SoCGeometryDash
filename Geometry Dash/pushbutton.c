#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h> // For struct timespec
#include "defines.h"

// --- Function Prototypes ---
void reconfig_animation(int);

// --- Extern Global Variables ---
extern int boxes_to_draw;
extern int dx_box[], dy_box[]; // amount to move boxes in animation
extern int shifted_dx_dy;          // used to speed up/slow down animation
extern struct timespec animation_time; // used to control animation speed

/*
 * This routine checks which KEY has been pressed. It performs:
 * KEY0: speeds up the animation
 * KEY1: slows down the animation
 * KEY2: decreases # of boxes
 * KEY3: increases # of boxes
 */
void pushbutton(int press) {
    // TODO 1: Implement the logic to handle pushbutton presses.
    // HINT: Check for KEY0, KEY1, KEY2, and KEY3.
    if (press & KEY0) {
        reconfig_animation(FASTER);
    }
    if (press & KEY1) {
        reconfig_animation(SLOWER);
    }
    if (press & KEY2) {
        if (boxes_to_draw > 1) {
            boxes_to_draw--;
        }
    }
    if (press & KEY3) {
        if (boxes_to_draw < NUM_BOXES_MAX) {
            boxes_to_draw++;
        }
    }
    // END TODO 1
    return;
}

/*
 * Change the speed of the animation.
 */
void reconfig_animation(int action) {
    int i, counter;
    long long current_delay = (long long)animation_time.tv_sec * 1000000000 + animation_time.tv_nsec;

    // TODO 2: Implement the logic to adjust animation speed.
    // HINT: Handle the 'FASTER' and 'SLOWER' actions.
    if (action == FASTER) {
        // First, reduce the nanosleep delay
        if (current_delay > 0) {
            current_delay /= 2;
            if (current_delay < MIN_LOAD) current_delay = 0; // Go to max speed
        }
        // If already at max speed (no delay), increase the pixel shift
        else if (shifted_dx_dy < MAX_SHIFT) {
            shifted_dx_dy++;
            for (i = 0; i < NUM_BOXES_MAX; ++i) {
                dx_box[i] <<= 1;
                dy_box[i] <<= 1;
            }
        }
    } else if (action == SLOWER) {
        // First, reduce the pixel shift
        if (shifted_dx_dy > 0) {
            shifted_dx_dy--;
            for (i = 0; i < NUM_BOXES_MAX; ++i) {
                dx_box[i] >>= 1;
                dy_box[i] >>= 1;
            }
        }
        // If at minimum shift, increase the nanosleep delay
        else {
            if (current_delay == 0) {
                current_delay = MIN_LOAD; // Start delay
            } else {
                current_delay *= 2; // Double the delay
            }
        }
    }
    
    // Update the animation_time struct
    animation_time.tv_sec = current_delay / 1000000000;
    animation_time.tv_nsec = current_delay % 1000000000;
    // END TODO 2
}