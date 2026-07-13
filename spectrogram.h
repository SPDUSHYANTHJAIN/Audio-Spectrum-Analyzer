#ifndef SPECTROGRAM_H
#define SPECTROGRAM_H

#include <stdint.h>

#define SAMPLE_RATE 44100
#define FFT_SIZE 2048
#define HOP_SIZE 1024

typedef struct
{
    int16_t *samples;
    int numSamples;
} AudioData;

/* Reads a WAV file and returns the audio samples */
AudioData readWavFile(const char *filename);

/* Releases dynamically allocated memory */
void freeAudio(AudioData *audio);

/* Generates the Hann window */
void generateHannWindow(double window[]);

/* Generates the spectrogram and saves it as CSV */
void generateSpectrogram(
    AudioData *audio,
    const char *csvFile
);

#endif