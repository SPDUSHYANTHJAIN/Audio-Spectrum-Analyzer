#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <fftw3.h>

#include "spectrogram.h"

AudioData readWavFile(const char *filename)
{
    AudioData audio;

    audio.samples = NULL;
    audio.numSamples = 0;

    FILE *fp = fopen(filename, "rb");

    if(fp == NULL)
    {
        printf("Error opening %s\n", filename);
        return audio;
    }

    fseek(fp, 0, SEEK_END);

    long fileSize = ftell(fp);

    long dataSize = fileSize - 44;

    audio.numSamples = dataSize / sizeof(int16_t);

    rewind(fp);

    fseek(fp, 44, SEEK_SET);

    audio.samples = (int16_t *)malloc(
        audio.numSamples * sizeof(int16_t));

    if(audio.samples == NULL)
    {
        printf("Memory Allocation Failed!\n");

        fclose(fp);

        return audio;
    }

    fread(audio.samples,
          sizeof(int16_t),
          audio.numSamples,
          fp);

    fclose(fp);

    return audio;
}

void freeAudio(AudioData *audio)
{
    if(audio->samples != NULL)
    {
        free(audio->samples);

        audio->samples = NULL;
    }

    audio->numSamples = 0;
}

void generateHannWindow(double window[])
{
    for(int i = 0; i < FFT_SIZE; i++)
    {
        window[i] =
            0.5 * (1 - cos((2 * M_PI * i) / (FFT_SIZE - 1)));
    }
}

void generateSpectrogram(
    AudioData *audio,
    const char *csvFile)
{
    printf("Generating Hann Window...\n");

    double window[FFT_SIZE];

    generateHannWindow(window);

    int numFrames =
        (audio->numSamples - FFT_SIZE) / HOP_SIZE + 1;

    printf(
        "Total Frames : %d\n",
        numFrames);

    FILE *csv =
        fopen(
        csvFile,
        "w");

    if(csv == NULL)
    {
        printf(
        "Unable to create CSV file.\n");

        return;
    }

    double *input =
        fftw_malloc(
        sizeof(double) *
        FFT_SIZE);

    fftw_complex *output =
        fftw_malloc(
        sizeof(fftw_complex) *
        (FFT_SIZE/2 + 1));

    if(input == NULL ||
       output == NULL)
    {
        printf(
        "FFTW memory allocation failed.\n");

        fclose(csv);

        return;
    }

    fftw_plan plan =
        fftw_plan_dft_r2c_1d(
            FFT_SIZE,
            input,
            output,
            FFTW_ESTIMATE);

    printf("Processing Frames...\n");

    for(int frame = 0;
        frame < numFrames;
        frame++)
    {
        int start =
            frame *
            HOP_SIZE;

        for(int i = 0;
            i < FFT_SIZE;
            i++)
        {
            input[i] =
                audio->samples[start + i] * window[i];
        }

        fftw_execute(plan);

        for(int k = 0;
            k < FFT_SIZE/2 + 1;
            k++)
        {
            double real =
                output[k][0];

            double imag =
                output[k][1];

            double magnitude =
                sqrt(real * real + imag * imag);

            double db =
                20 * log10(magnitude + 1e-6);

            fprintf(csv,"%lf",db);

            if(k != FFT_SIZE/2)
            {
                fprintf(csv,",");
            }
        }

        fprintf(csv,"\n");

        if((frame + 1) % 25 == 0 ||
           frame == numFrames - 1)
        {
            printf(
            "Processed %d / %d Frames\n",
            frame + 1,
            numFrames);
        }
    }

    printf("\nSaving spectrogram data...\n");

    fclose(csv);

    fftw_destroy_plan(plan);

    fftw_free(input);

    fftw_free(output);

    printf("\n====================================\n");
    printf(" Spectrogram Generation Complete\n");
    printf("====================================\n");

    printf("Output File : %s\n", csvFile);

    printf("FFT Size    : %d\n", FFT_SIZE);

    printf("Hop Size    : %d\n", HOP_SIZE);

    printf("Frames      : %d\n", numFrames);

    printf("Frequency Bins : %d\n", FFT_SIZE/2 + 1);

    printf("Sample Rate : %d Hz\n", SAMPLE_RATE);

    printf("\nCSV Successfully Generated!\n");
}