/* func_0015D520 -- 104 bytes.
 *
 * A function of the boot executable at 0x0015D520; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Marks the pool entry that holds the given buffer as free. Returns 0.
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

int func_0015D520(BufferPool *self, float *data)
{
    int i;

    if (self->buffers) {
        for (i = 0; i < self->system->bufferCount; i++) {
            if (self->buffers[i].data == data) {
                self->buffers[i].used = 0;
                break;
            }
        }
    }
    return 0;
}
