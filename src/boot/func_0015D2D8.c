/* func_0015D2D8 -- 428 bytes.
 *
 * A function of the boot executable at 0x0015D2D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Hands out a mixing buffer of a pool. The list of buffers is allocated on first
 * use. The first buffer that exists and is not in use is cleared and given;
 * otherwise a new one is allocated in the first empty entry. Mode 7 counts as 6
 * channels. Returns 0, or 43 when an allocation fails.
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
typedef struct Globals {
    int unk_00;
    void *memory; /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern const char D_00201828[];
extern void *func_00139130(void *memory, int size, const char *file, int line, int flags);
extern void *func_001848AC(void *dest, int value, unsigned int size);

int func_0015D2D8(BufferPool *self, float **data)
{
    int i;
    int entry = self->system->bufferCount;
    int channels = self->system->channelCount;
    int size;

    if (!self->buffers) {
        self->buffers = func_00139130(D_001B7E50->memory, entry * sizeof(Buffer), D_00201828, 52, 0);
        if (!self->buffers) return 43;
    }
    if (self->system->speakerMode == 7) channels = 6;

    for (i = 0; i < self->system->bufferCount; i++) {
        if (!self->buffers[i].used && self->buffers[i].data) {
            int size = self->system->blockLength * sizeof(float);
            func_001848AC(self->buffers[i].data, 0, channels * size);
            self->buffers[i].used = 1;
            *data = self->buffers[i].data;
            return 0;
        }
        if (!self->buffers[i].data && i < entry) entry = i;
    }

    size = self->system->blockLength * sizeof(float);
    self->buffers[entry].data = func_00139130(D_001B7E50->memory, channels * size, D_00201828, 97, 0);
    if (!self->buffers[entry].data) return 43;
    self->buffers[entry].used = 1;
    *data = self->buffers[entry].data;
    return 0;
}
