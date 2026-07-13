#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <fftw3.h>

#define SAMPLE_RATE 44100

int main()
{
    FILE *fp = fopen("recorded_audio.wav", "rb");

    if (fp == NULL)
    {
        printf("Cannot open recorded_audio.wav\n");
        return -1;
    }

    fseek(fp, 44, SEEK_SET);

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    long dataSize = fileSize - 44;
    int numSamples = dataSize / sizeof(int16_t);

    rewind(fp);

    fseek(fp, 44, SEEK_SET);

    int16_t *audioData = malloc(numSamples * sizeof(int16_t));

    fread(audioData, sizeof(int16_t), numSamples, fp);

    fclose(fp);

    double *input = fftw_malloc(sizeof(double) * numSamples);
    fftw_complex *output =
        fftw_malloc(sizeof(fftw_complex) * numSamples);

    for (int i = 0; i < numSamples; i++)
    {
        input[i] = (double)audioData[i];
    }

    fftw_plan plan =
        fftw_plan_dft_r2c_1d(
            numSamples,
            input,
            output,
            FFTW_ESTIMATE);

    fftw_execute(plan);

    double maxMagnitude = 0;
    int maxBin = 0;

    for (int i = 1; i < numSamples / 2; i++)
    {
        double real = output[i][0];
        double imag = output[i][1];

        double magnitude =
            sqrt(real * real + imag * imag);

        if (magnitude > maxMagnitude)
        {
            maxMagnitude = magnitude;
            maxBin = i;
        }
    }

    double peakFrequency =
        ((double)maxBin * SAMPLE_RATE) / numSamples;

    printf("\n");
    printf("====================\n");
    printf(" FFT ANALYSIS DONE\n");
    printf("====================\n");
    printf("Samples Read : %d\n", numSamples);
    printf("Peak Frequency : %.2f Hz\n", peakFrequency);

    fftw_destroy_plan(plan);
    fftw_free(input);
    fftw_free(output);

    free(audioData);

    return 0;
}