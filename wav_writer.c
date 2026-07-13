#include "wav_writer.h"
#include <stdio.h>

void write_wav(
    const char *filename,
    int16_t *data,
    int samples,
    int sampleRate)
{
    FILE *fp = fopen(filename, "wb");

    int dataSize = samples * sizeof(int16_t);
    int fileSize = 36 + dataSize;

    fwrite("RIFF",1,4,fp);
    fwrite(&fileSize,4,1,fp);
    fwrite("WAVE",1,4,fp);

    fwrite("fmt ",1,4,fp);

    int fmtSize = 16;
    short format = 1;
    short channels = 1;
    int byteRate = sampleRate * 2;
    short blockAlign = 2;
    short bits = 16;

    fwrite(&fmtSize,4,1,fp);
    fwrite(&format,2,1,fp);
    fwrite(&channels,2,1,fp);
    fwrite(&sampleRate,4,1,fp);
    fwrite(&byteRate,4,1,fp);
    fwrite(&blockAlign,2,1,fp);
    fwrite(&bits,2,1,fp);

    fwrite("data",1,4,fp);
    fwrite(&dataSize,4,1,fp);

    fwrite(data,sizeof(int16_t),samples,fp);

    fclose(fp);
}