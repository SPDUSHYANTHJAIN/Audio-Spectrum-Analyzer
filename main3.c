#include <stdio.h>
#include "spectrogram.h"

int main()
{
    printf("=========================================\n");
    printf("      AUDIO SPECTRUM ANALYZER\n");
    printf("=========================================\n\n");

    printf("Opening recorded_audio.wav...\n");

    AudioData audio = readWavFile("recorded_audio.wav");

    if(audio.samples == NULL)
    {
        printf("Error reading audio file.\n");
        return -1;
    }

    printf("Successfully loaded audio.\n");

    printf("Number of Samples : %d\n", audio.numSamples);

    printf("\nGenerating Spectrogram...\n");

    generateSpectrogram(&audio, "spectrogram.csv");

    printf("\nSpectrogram generated successfully!\n");

    printf("Output File : spectrogram.csv\n");

    freeAudio(&audio);

    printf("\nDone!\n");

    return 0;
}