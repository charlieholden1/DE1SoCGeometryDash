Geometry Dash Clone (DE1-SoC)

A platformer game clone written in C for the Altera DE1-SoC FPGA board. 
It features custom VGA graphics drivers, physics-based movement (Cube, Ship, Wave modes), and a file-based level system.

📋 Prerequisites

Hardware: Altera DE1-SoC Board.
Peripherals: VGA Monitor connected to the board.
OS: Linux (running on the DE1-SoC ARM processor).
Drivers: Ensure the standard SW (Switch) and KEY (Pushbutton) character device drivers are loaded at /dev/SW and /dev/KEY.

📂 Project Structure

dash.c: Main game loop, state machine, and physics logic.
video.c: Kernel Module. The low-level driver for the FPGA VGA buffer.
levels.c: specific level parsing logic.
wrappers.c: User-space helper functions to talk to device drivers.
audio.c: Standalone audio synthesis test program.
*.h: Header files for fonts, bitmaps, and game structures.
*.txt: Level layout files (e.g., level1.txt).

🛠️ Compilation Instructions

1. Create the Makefile
Create a file named Makefile in the project directory with the content provided in the section below.

2. Compile the Kernel Modules
The video driver is a Linux Kernel Module. You must compile it against your kernel headers.

make driver
This produces a video.ko file.

To make the KEY_SW modile:
make -C /lib/modules/$(uname -r)/build M=$(pwd) obj-m=KEY_SW.o modules

3. Compile the Game
Compile the main game executable.

make game
This produces a dash executable.

🚀 How to Run
1. Load the Video Driver
Before running the game, you must insert the kernel module into the running kernel. You need root privileges for this.

sudo insmod video.ko
sudo insmod KEY_SW.ko