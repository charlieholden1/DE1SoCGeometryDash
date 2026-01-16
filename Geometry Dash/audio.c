#include <stdio.h>
#include <math.h>
#include "audio.h" 
#include "physical.h"

double frequencies[] = {
    261.63, 277.18, 293.66, 311.13, 329.63, 349.23, 369.99, 
    391.99, 415.30, 440.00, 466.16, 493.88, 523.25
};

int main()
{
    printf("starting audio output...\n");

    if(open_audio() == -1)
    {
        printf("error opening audio..\n");
        return -1;
    }
    
    int total_notes = sizeof(frequencies) / sizeof(double);

    double duration_sec = 0.3;

    int samples_per_note = (int)(SAMPLING_RATE * duration_sec);

    int i = 0;
    for (i = 0; i < total_notes; i++) {
        double freq = frequencies[i];
        
        // 3. Generate the Sine Wave for 300ms
        int t = 0;
        for (t = 0; t < samples_per_note; t++) {
            // Formula: Volume * sin( 2 * PI * Frequency * time_index / Sampling_Rate )
            double rad = 2.0 * PI * freq * (double)t / (double)SAMPLING_RATE;
            double sample_val = MAX_VOLUME * sin(rad);
            
            int sample_int = (int)sample_val;

            // Write identical audio to Left and Right channels
            write_audio(sample_int, sample_int);
        }
    }

    printf("Finished playing scale.\n");
    close_audio();
    return 0;

}