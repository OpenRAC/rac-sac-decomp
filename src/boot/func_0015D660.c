/* func_0015D660 -- 204 bytes.
 *
 * A function of the boot executable at 0x0015D660; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the memory of a pool to func_001494C8 as kind 5: the list of buffers
 * and each allocated buffer. Mode 7 counts as 6 channels. Returns 0.
 */

typedef struct System {
    char pad_000[0x154];
    int bufferCount;  /* 0x154 */
    char pad_158[0x504 - 0x158];
    int blockLength;  /* 0x504 */
    int channelCount; /* 0x508 */
    char pad_50C[0x984 - 0x50C];
    int speakerMode;  /* 0x984 */
} System;
typedef struct Buffer {
    int used;    /* 0x00 */
    float *data; /* 0x04 */
} Buffer;
typedef struct BufferPool {
    int unk_00;
    Buffer *buffers; /* 0x04 */
    System *system;  /* 0x08 */
} BufferPool;

extern void func_001494C8(void *tracker, int kind, int size);

int func_0015D660(BufferPool *self, void *tracker)
{
    int i;
    int channels;

    if (self->buffers) {
        func_001494C8(tracker, 5, self->system->bufferCount * sizeof(Buffer));
        channels = self->system->channelCount;
        if (self->system->speakerMode == 7) channels = 6;
        for (i = 0; i < self->system->bufferCount; i++) {
            if (self->buffers[i].data) {
                int size = self->system->blockLength * sizeof(float);
                func_001494C8(tracker, 5, channels * size);
            }
        }
    }
    return 0;
}
