/* func_0015D588 -- 216 bytes.
 *
 * A function of the boot executable at 0x0015D588; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Frees every buffer of a pool, then the list of buffers itself. Returns 0.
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
extern void func_00138FD8(void *memory, void *block, const char *file, int line, unsigned int type);

#define FILE_NAME "../src/fmod_speakerlevels_pool.cpp"

/* Frees a block of the general type 0. */
static __inline__ void Free(void *memory, void *block, const char *file, int line)
{
    func_00138FD8(memory, block, file, line, 0);
}

static __inline__ int HasBuffers(BufferPool *self)
{
    return self->buffers != 0;
}

int func_0015D588(BufferPool *self)
{
    int i;

    if (HasBuffers(self)) {
        for (i = 0; i < self->system->bufferCount; i++) {
            if (self->buffers[i].data) {
                Free(D_001B7E50->memory, self->buffers[i].data, FILE_NAME, 166);
                self->buffers[i].data = 0;
            }
        }
        Free(D_001B7E50->memory, self->buffers, FILE_NAME, 171);
        self->buffers = 0;
    }
    return 0;
}
