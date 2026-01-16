#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <asm/io.h>
#include <asm/uaccess.h>
#include "address_map_arm.h"

// --- Function Prototypes ---
void get_screen_specs(volatile int *); // get size of pixel buffer
void clear_screen(void);              // clear pixel bufer
void wait_for_vsync(volatile int *);
void get_char_specs(volatile int *); // get size of character buffer
void erase_chars(void);              // clear character buffer
void draw_line(int, int, int, int, short int);
void draw_box(int, int, int, int, short int);
void plot_pixel(int, int, short int);
void draw_str(int, int, char *);
void draw_char(int, int, char);

// --- Character Device Prototypes ---
static int device_open(struct inode *, struct file *);
static int device_release(struct inode *, struct file *);
static ssize_t device_read(struct file *, char *, size_t, loff_t *);
static ssize_t device_write(struct file *, const char *, size_t, loff_t *);

// --- Helper Macro ---
#define ABS(x) (((x) > 0) ? (x) : -(x))

// --- Character Device Globals ---
#define SUCCESS 0
#define DEV_NAME "video"
#define VIDEO_BYTES 14 // number of bytes to return when read
#define VIDEO_SIZE 128 // max number of bytes accepted for a write

static dev_t dev_no = 0;
static struct cdev *video_cdev = NULL;
static struct class *video_class = NULL;

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .read = device_read,
    .write = device_write,
    .open = device_open,
    .release = device_release
};

// --- Video Hardware Globals ---
void *LW_virtual;               // used to map physical addresses for the light-weight bridge
volatile int *pixel_ctrl_ptr;   // virtual address of pixel buffer DMA controller
volatile int *char_ctrl_ptr;    // virtual address of character buffer controller
int back_buffer;                // current location of pixel back buffer
void *FPGA_ONCHIP_virtual;      // virtual addresses for the FPGA on-chip memory
void *char_buffer;              // virtual addresses for the character buffer
void *SDRAM_virtual;            // virtual addresses for the SDRAM memory
int resolution_x, resolution_y; // VGA screen size
int char_x, char_y;             // character screen size

/* Code to initialize the video driver */
static int __init start_video(void) {
    int err;

    // (Code from Part IV for registering char device...)
    err = alloc_chrdev_region(&dev_no, 0, 1, DEV_NAME);
    if (err < 0) { /* ... error handling ... */ printk(KERN_ERR "video: alloc_chrdev_region() failed\n"); return err; }
    video_class = class_create(THIS_MODULE, DEV_NAME);
    video_cdev = cdev_alloc();
    video_cdev->ops = &fops;
    video_cdev->owner = THIS_MODULE;
    err = cdev_add(video_cdev, dev_no, 1);
    if (err < 0) { /* ... error handling ... */ printk(KERN_ERR "video: cdev_add() failed\n"); return err; }
    device_create(video_class, NULL, dev_no, NULL, DEV_NAME);

    // Map the Lightweight (LW) bridge to access control registers
    LW_virtual = ioremap_nocache(LW_BRIDGE_BASE, LW_BRIDGE_SPAN);
    if (LW_virtual == 0) {
        printk(KERN_ERR "video: ioremap_nocache(LW_BRIDGE_BASE) failed\n");
        return -EIO;
    }
 
    // Map the SDRAM to use as a pixel frame buffer
    SDRAM_virtual = ioremap_nocache(SDRAM_BASE, SDRAM_SPAN);
    if (SDRAM_virtual == 0) {
        printk(KERN_ERR "video: ioremap_nocache(SDRAM_BASE) failed\n");
        return -EIO;
    }
 
    // Map the character buffer memory
    char_buffer = ioremap_nocache(FPGA_CHAR_BASE, FPGA_CHAR_SPAN);
    if (char_buffer == 0) {
        printk(KERN_ERR "video: ioremap_nocache(FPGA_CHAR_BASE) failed\n");
        return -EIO;
    }
 
    // Point pixel controller pointer to its mapped virtual address
    pixel_ctrl_ptr = (unsigned int *)(LW_virtual + PIXEL_BUF_CTRL_BASE);

    get_screen_specs(pixel_ctrl_ptr);
    *(pixel_ctrl_ptr + 1) = FPGA_ONCHIP_BASE;
    back_buffer = (int)FPGA_ONCHIP_virtual;
    clear_screen();
    wait_for_vsync(pixel_ctrl_ptr);
    *(pixel_ctrl_ptr + 1) = SDRAM_BASE;
    back_buffer = (int)SDRAM_virtual;
    clear_screen();

    // TODO 2: Initialize the character buffer.
    // HINT: Point 'char_ctrl_ptr' to CHAR_BUF_CTRL_BASE.
    // Call get_char_specs() and erase_chars().
    char_ctrl_ptr = (unsigned int *)(LW_virtual + CHAR_BUF_CTRL_BASE);
    get_char_specs(char_ctrl_ptr);
    erase_chars();
    // END TODO 2

    return 0;
}

/* Function to find the VGA screen specifications */
void get_screen_specs(volatile int *pixel_ctrl_ptr) {
    // (Completed in Part IV)
    int resolution_reg;
    resolution_reg = *(pixel_ctrl_ptr + 2);
    resolution_x = resolution_reg & 0xFFFF;
    resolution_y = resolution_reg >> 16;
}

/* Function to clear the pixel buffer */
void clear_screen() {
    // (Completed in Part IV)
    int y, x;
    for (x = 0; x < resolution_x; x++)
        for (y = 0; y < resolution_y; y++)
            plot_pixel(x, y, 0);
}

/* Function to plot a single 16-bit pixel */
void plot_pixel(int x, int y, short int color) {
    // (Completed in Part IV)
    if (x < 0 || x >= resolution_x || y < 0 || y >= resolution_y) {
        return;
    }
    
    *(short int *)(back_buffer + (y << 10) + (x << 1)) = color;
}

/* Function to find the character buffer specifications */
void get_char_specs(volatile int *char_ctrl_ptr) {
    // TODO 3: Read the character buffer dimensions.
    // HINT: Read the Resolution register (offset 2) from 'char_ctrl_ptr'
    // and store the dimensions in 'char_x' and 'char_y'.
    int resolution_reg;
    resolution_reg = *(char_ctrl_ptr + 2);
    char_x = resolution_reg & 0xFFFF;
    char_y = resolution_reg >> 16;
    // END TODO 3
}

/* Function to erase the character buffer */
void erase_chars() {
    // TODO 4: Clear the character buffer.
    // HINT: Use nested loops to call draw_char(x, y, ' ').
    int x, y;
    for (x = 0; x < char_x; x++) {
        for (y = 0; y < char_y; y++) {
            draw_char(x, y, ' ');
        }
    }
    // END TODO 4
}

/* This function waits for vertical synchronization */
void wait_for_vsync(volatile int *pixel_ctrl_ptr) {
    // (Completed in Part IV)
    volatile int status;
    *pixel_ctrl_ptr = 1;
    status = *(pixel_ctrl_ptr + 3);
    while ((status & 0x01) != 0) {
        status = *(pixel_ctrl_ptr + 3);
    }
    if (*(pixel_ctrl_ptr + 1) == SDRAM_BASE)
        back_buffer = (int)SDRAM_virtual;
    else
        back_buffer = (int)FPGA_ONCHIP_virtual;
}

/* Function to draw a filled box */
void draw_box(int x1, int y1, int x2, int y2, short int color) {
    // (Completed in Part IV)
    int y, x;
    for (x = x1; x <= x2; x++)
        for (y = y1; y <= y2; y++)
            plot_pixel(x, y, color);
}

/* Function to draw a line */
void draw_line(int x0, int y0, int x1, int y1, short int color) {
    // (Completed in Part II/IV)
    register int x_0 = x0, y_0 = y0, x_1 = x1, y_1 = y1;
    register char steep = (ABS(y_1 - y_0) > ABS(x_1 - x_0)) ? 1 : 0;
    register int deltax, deltay, tmp, error, ystep, x, y;
    if (steep > 0) { tmp = x_0; x_0 = y_0; y_0 = tmp; tmp = x_1; x_1 = y_1; y_1 = tmp; }
    if (x_0 > x_1) { tmp = x_0; x_0 = x_1; x_1 = tmp; tmp = y_0; y_0 = y_1; y_1 = tmp; }
    deltax = x_1 - x_0; deltay = ABS(y_1 - y_0); error = -(deltax / 2); y = y_0;
    if (y_0 < y_1) ystep = 1; else ystep = -1;
    for (x = x_0; x <= x_1; x++) {
        if (steep == 1) plot_pixel(y, x, color); else plot_pixel(x, y, color);
        error = error + deltay;
        if (error > 0) { y = y + ystep; error = error - deltax; }
    }
}

/* Draws one character at text coordinates (x, y) */
void draw_char(int x, int y, char c) {
    // TODO 5: Write a single character to the character buffer.
    // HINT: Calculate the address offset: (y << 7) + x.
    // Write 'c' to (char_buffer + offset).
    if (x < char_x && y < char_y) {
        *(char *)(char_buffer + (y << 7) + x) = c;
    }
    // END TODO 5
}

/* Draws a null-terminated string at text coordinates (x, y) */
void draw_str(int x, int y, char *msg) {
    // TODO 6: Write a string to the character buffer.
    // HINT: Loop through the string 'msg' and call draw_char() for each character.
    int i = 0;
    while (msg[i] != '\0') {
        if ((x + i) < char_x) { // Prevent writing past the end of the line
            draw_char(x + i, y, msg[i]);
        }
        i++;
    }
    // END TODO 6
}

/* Called when the driver is removed from the kernel */
static void __exit stop_video(void) {
    // (Code from Part IV for restoring pixel controller...)
    *(pixel_ctrl_ptr + 1) = FPGA_ONCHIP_BASE;
    wait_for_vsync(pixel_ctrl_ptr);
    *(pixel_ctrl_ptr + 1) = FPGA_ONCHIP_BASE;
    
    // TODO 7: Unmap all memory regions.
    // HINT: Unmap all four virtual memory pointers.
    iounmap(LW_virtual);
    iounmap(FPGA_ONCHIP_virtual);
    iounmap(SDRAM_virtual);
    iounmap(char_buffer);
    // END TODO 7

    // (Code from Part IV for unregistering char device...)
    device_destroy(video_class, dev_no);
    cdev_del(video_cdev);
    class_destroy(video_class);
    unregister_chrdev_region(dev_no, 1);
}

static int device_open(struct inode *inode, struct file *file) {
    return SUCCESS;
}

static int device_release(struct inode *inode, struct file *file) {
    return 0;
}

/* Called when a process reads from the video */
static ssize_t device_read(struct file *filp, char *buffer, size_t length, loff_t *offset) {
    char themessage[VIDEO_BYTES + 1];
    size_t bytes;

    // TODO 8: Update the device_read function.
    // HINT: Use sprintf() to format the string with four values:
    // resolution_x, resolution_y, char_x, and char_y.
    sprintf(themessage, "%d %d %d %d", resolution_x, resolution_y, char_x, char_y);
    // END TODO 8

    bytes = VIDEO_BYTES - (*offset);
    if (bytes) {
        // (The sprintf line from the HINT goes here)
        if (copy_to_user(buffer, themessage, bytes) != 0)
            printk(KERN_ERR "/dev/%s: copy_to_user unsuccessful\n", DEV_NAME);
    }
    (*offset) = bytes;
    return bytes;
}

/* Called when a process writes to the video */
static ssize_t device_write(struct file *filp, const char *buffer, size_t length, loff_t *offset) {
    char video_string[VIDEO_SIZE + 1];
    int bytes;
    char command[8];
    int x1, y1, x2, y2, color;
    char *msg_ptr;

    bytes = length > VIDEO_SIZE ? VIDEO_SIZE : length;
    if (copy_from_user(video_string, buffer, bytes) != 0)
        printk(KERN_ERR "/dev/%s: copy_from_user unsuccessful\n", DEV_NAME);

    video_string[bytes] = '\0';
    sscanf(video_string, "%s", command);

    // TODO 9: Add parsing for "erase" and "text" commands.
    if (strcmp(command, "erase") == 0) {
        erase_chars();
    } else if (strcmp(command, "text") == 0) {
        // Find the start of the message string
        msg_ptr = strchr(video_string, ' '); // Find first space
        if (msg_ptr) {
            msg_ptr++; // Point to "x,y msg"
            sscanf(msg_ptr, "%d,%d", &x1, &y1); // Parse x1, y1
            msg_ptr = strchr(msg_ptr, ' '); // Find space after "x,y"
            if (msg_ptr) {
                msg_ptr++; // Point to the start of the message
                draw_str(x1, y1, msg_ptr);
            }
        }
    }
    // END TODO 9

    // (Keep existing parsers for "clear", "sync", "pixel", "line", "box")
    if (strcmp(command, "clear") == 0) {
        clear_screen();
    } else if (strcmp(command, "sync") == 0) {
        wait_for_vsync(pixel_ctrl_ptr);
    } else if (strcmp(command, "pixel") == 0) {
        sscanf(video_string, "pixel %d,%d %X", &x1, &y1, &color);
        plot_pixel(x1, y1, (short)color);
    } else if (strcmp(command, "line") == 0) {
        sscanf(video_string, "line %d,%d %d,%d %X", &x1, &y1, &x2, &y2, &color);
        draw_line(x1, y1, x2, y2, (short)color);
    } else if (strcmp(command, "box") == 0) {
        sscanf(video_string, "box %d,%d %d,%d %X", &x1, &y1, &x2, &y2, &color);
        draw_box(x1, y1, x2, y2, (short)color);
    }
    
    return length;
}

// --- Kernel Module Macros ---
MODULE_LICENSE("GPL");
module_init(start_video);
module_exit(stop_video);