#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include "wrappers.h"

/* Wrappers for the slider switch SW character device driver */
int SW_FD = -1;

#define SW_CHAR_DEV "/dev/SW"
#define SW_BYTES 4             // number of bytes to read from SW device

#define BUF_SIZE 32            // reserve some buffer space
char SW_buffer[BUF_SIZE];      // buffer for SW data

/**
 * Opens the slide switch SW device.
 * Return: 1 on success, else 0
 */
int SW_open( ) {
    // TODO 1: Open the SW_CHAR_DEV device.
    // HINT: Use open() with O_RDWR and store the file descriptor in SW_FD.
    SW_FD = open(SW_CHAR_DEV, O_RDWR);
    if (SW_FD == -1) {
        fprintf(stderr, "Error opening %s: %s\n", SW_CHAR_DEV, strerror(errno));
        return 0;
    }
    // END TODO 1
    return 1;
}

/**
 * Reads the slide switch SW device
 * Parameter data: pointer for returning data
 * Return: 1 on success, else 0
 */
int SW_read(int *data) {
    // TODO 2: Read the SW_CHAR_DEV device.
    // HINT: Use read() to read SW_BYTES from SW_FD and sscanf() to parse the hex value.
    int bytes_read;
    bytes_read = read(SW_FD, SW_buffer, SW_BYTES);
    if (bytes_read < 0) {
        fprintf(stderr, "Error reading %s: %s\n", SW_CHAR_DEV, strerror(errno));
        return 0;
    }
    SW_buffer[bytes_read] = '\0'; // Null-terminate
    sscanf(SW_buffer, "%x", data);
    // END TODO 2
    return 1;
}

/**
 * Closes the SW device
 * Return: void
 */
void SW_close( ) {
    // TODO 3: Close the SW_FD file descriptor.
    // HINT: Use close().
    if (SW_FD != -1) {
        close(SW_FD);
    }
    // END TODO 3
}

/* Wrappers for the pushbutton KEY character device driver */
int KEY_FD = -1;

#define KEY_CHAR_DEV "/dev/KEY"
#define KEY_BYTES 2            // number of bytes to read from KEY device

char KEY_buffer[BUF_SIZE];     // buffer for KEY data

/**
 * Opens the pushbutton KEY device
 * Return: 1 on success, else 0
 */
int KEY_open( ) {
    // TODO 4: Open the KEY_CHAR_DEV device.
    // HINT: Use open() with O_RDWR and store the file descriptor in KEY_FD.
    KEY_FD = open(KEY_CHAR_DEV, O_RDWR);
    if (KEY_FD == -1) {
        fprintf(stderr, "Error opening %s: %s\n", KEY_CHAR_DEV, strerror(errno));
        return 0;
    }
    // END TODO 4
    return 1;
}

/**
 * Reads the pushbutton KEY device
 * Parameter data: pointer for returning data
 * Return: 1 on success, else 0
 */
int KEY_read(int *data) {
    // TODO 5: Read the KEY_CHAR_DEV device.
    // HINT: Use read() to read KEY_BYTES from KEY_FD and sscanf() to parse the hex value.
    int bytes_read;
    bytes_read = read(KEY_FD, KEY_buffer, KEY_BYTES);
    if (bytes_read != KEY_BYTES) {
        fprintf(stderr, "Error reading %s: %s\n", KEY_CHAR_DEV, strerror(errno));
        return 0;
    }
    KEY_buffer[bytes_read] = '\0'; // Null-terminate
    sscanf(KEY_buffer, "%x", data);
    // END TODO 5
    return 1;
}

/**
 * Closes the KEY device
 * Return: void
 */
void KEY_close( ) {
    // TODO 6: Close the KEY_FD file descriptor.
    // HINT: Use close().
    if (KEY_FD != -1) {
        close(KEY_FD);
    }
    // END TODO 6
}

/* Wrappers for the VGA video character device driver */
int video_FD = -1;

#define video_CHAR_DEV "/dev/video"

#define VIDEO_BYTES 14         // number of bytes to read from video device

char video_buffer[BUF_SIZE];   // buffer for video data

/**
 * Opens the VGA video device.
 * Return: 1 on success, else 0
 */
int video_open( ) {
    // TODO 7: Open the video_CHAR_DEV device.
    // HINT: Use open() with O_RDWR and store the file descriptor in video_FD.
    video_FD = open(video_CHAR_DEV, O_RDWR);
    if (video_FD == -1) {
        fprintf(stderr, "Error opening %s: %s\n", video_CHAR_DEV, strerror(errno));
        return 0;
    }
    // END TODO 7
    return 1;
}

/**
 * Reads the VGA video device
 * ... (parameters for resolutions) ...
 * Return: 1 on success, else 0
 */
int video_read(int *columns, int *rows, int *tcolumns, int *trows) {
    // TODO 8: Read the video_CHAR_DEV device.
    // HINT: Use read() to read VIDEO_BYTES and sscanf() to parse the four values.
    int bytes_read;
    bytes_read = read(video_FD, video_buffer, VIDEO_BYTES);
    if (bytes_read != VIDEO_BYTES) {
        fprintf(stderr, "Error reading %s: %s\n", video_CHAR_DEV, strerror(errno));
        return 0;
    }
    video_buffer[bytes_read] = '\0'; // Null-terminate
    sscanf(video_buffer, "%d %d %d %d", columns, rows, tcolumns, trows);
    // END TODO 8
    return 1;
}

/**
 * Clears all graphics on the VGA video device
 * Return: void
 */
void video_clear( ) {
    // TODO 9: Send the "clear" command to the video device.
    // HINT: Use write() to send the "clear" string to video_FD.
    if (video_FD != -1) {
        write(video_FD, "clear", strlen("clear"));
    }
    // END TODO 9
}

/**
 * Performs synchronization (swaps front/back buffers)
 */
void video_show( ) {
    // TODO 10: Send the "sync" command to the video device.
    // HINT: Use write() to send the "sync" string.
    if (video_FD != -1) {
        write(video_FD, "sync", strlen("sync"));
    }
    // END TODO 10
}

/**
 * Colors a pixel on the VGA video device
 * ... (parameters) ...
 * Return: void
 */
void video_pixel(int x, int y, short color) {
    // TODO 11: Send a "pixel" command to the video device.
    // HINT: Use sprintf() to format the command and write() it.
    if (video_FD != -1) {
        sprintf(video_buffer, "pixel %d,%d %X", x, y, color);
        write(video_FD, video_buffer, strlen(video_buffer));
    }
    // END TODO 11
}

/**
 * Draws a line on the VGA video device
 * ... (parameters) ...
 * Return: void
 */
void video_line(int x1, int y1, int x2, int y2, short color) {
    // TODO 12: Send a "line" command to the video device.
    // HINT: Use sprintf() to format the command and write() it.
    if (video_FD != -1) {
        sprintf(video_buffer, "line %d,%d %d,%d %X", x1, y1, x2, y2, color);
        write(video_FD, video_buffer, strlen(video_buffer));
    }
    // END TODO 12
}

/**
 * Draws a filled box on the VGA video device
 * ... (parameters) ...
 * Return: void
 */
void video_box(int x1, int y1, int x2, int y2, short color) {
    // TODO 13: Send a "box" command to the video device.
    // HINT: Use sprintf() to format the command and write() it.
    if (video_FD != -1) {
        sprintf(video_buffer, "box %d,%d %d,%d %X", x1, y1, x2, y2, color);
        write(video_FD, video_buffer, strlen(video_buffer));
    }
    // END TODO 13
}

/**
 * Draws text on the VGA video device
 * ... (parameters) ...
 * Return: void
 */
void video_text(int x, int y, char *msg) {
    // TODO 14: Send a "text" command to the video device.
    // HINT: Use sprintf() to format the command and write() it.
    if (video_FD != -1) {
        sprintf(video_buffer, "text %d,%d %s", x, y, msg);
        write(video_FD, video_buffer, strlen(video_buffer));
    }
    // END TODO 14
}

/**
 * Erases all text on the VGA video device
 * Return: void
 */
void video_erase( ) {
    // TODO 15: Send the "erase" command to the video device.
    // HINT: Use write() to send the "erase" string.
    if (video_FD != -1) {
        write(video_FD, "erase", strlen("erase"));
    }
    // END TODO 15
}

/**
 * Closes the VGA video device
 * Return: void
 */
void video_close ( ) {
    // TODO 16: Close the video_FD file descriptor.
    // HINT: Use close().
    if (video_FD != -1) {
        close(video_FD);
    }
    // END TODO 16
}