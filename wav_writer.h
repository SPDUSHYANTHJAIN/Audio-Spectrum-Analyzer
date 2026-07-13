#ifndef WAV_WRITER_H
#define WAV_WRITER_H

#include <stdint.h>

void write_wav(
    const char *filename,
    int16_t *data,
    int samples,
    int sampleRate);

#endif
