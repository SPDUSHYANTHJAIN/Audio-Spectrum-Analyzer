#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <portaudio.h>

#include "wav_writer.h"

#define SAMPLE_RATE 44100
#define RECORD_SECONDS 5
#define NUM_SAMPLES (SAMPLE_RATE * RECORD_SECONDS)

int main()
{
    PaStream *stream;
    int16_t *buffer;

    buffer = malloc(NUM_SAMPLES * sizeof(int16_t));

    if(buffer == NULL)
    {
        printf("Memory Error\n");
        return -1;
    }

    Pa_Initialize();

    Pa_OpenDefaultStream(
        &stream,
        1,
        0,
        paInt16,
        SAMPLE_RATE,
        256,
        NULL,
        NULL);

    Pa_StartStream(stream);

    printf("Recording...\n");

    Pa_ReadStream(
        stream,
        buffer,
        NUM_SAMPLES);

    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();

    printf("Saving File...\n");

    write_wav(
        "recorded_audio.wav",
        buffer,
        NUM_SAMPLES,
        SAMPLE_RATE);

    free(buffer);

    printf("Done!\n");

    return 0;
}