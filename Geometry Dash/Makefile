# 1. Kernel Module (Assuming your driver file is videopt6.c)
#    (Also assumes your KEY driver is in another file, e.g., key_driver.c)
#    You need to add all your driver files here.
obj-m += video.o
# 2. Default Target
#    'all' now depends on 'modules' (the drivers) and 'dash' (the game)
all: modules dash

# 3. Kernel Module Build Rule
modules:
        make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

# 4. Game Application Build Rule
#    Dependencies now include levels.c and levels.h
dash: dash.c wrappers.c levels.c dash.h wrappers.h defines.h levels.h
        # Compile command now includes levels.c and the math library (-lm)
        gcc -Wall -std=gnu99 -o dash dash.c wrappers.c levels.c -lm

# 5. Clean Rule
clean:
        # Cleans the kernel module files
        make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
        # Cleans the 'dash' executable
        rm -f dash

# 6. Phony Targets
.PHONY: all modules clean