/* func_0016AE30 -- 396 bytes.
 *
 * A function of the boot executable at 0x0016AE30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the thread of an output object. When bit 0x400000 of the flags of the
 * system is set, the thread is driven by a semaphore, which is created here.
 * Otherwise the thread sleeps between its rounds: for a third of the length of
 * a mixing block in milliseconds, at least 1, or for 10 when a block lasts 20
 * or more. Returns 0 or the first error.
 */

typedef struct System {
    char pad_000[0x1C];
    unsigned int flags;     /* 0x01C */
    char pad_020[0x4DC];
    int rate;               /* 0x4FC */
} System;

typedef struct Output {
    char pad_000[0x34];
    System *system;         /* 0x034 */
    char pad_038[0xC0];
    char thread[0x130];     /* 0x0F8 */
    int useSemaphore;       /* 0x228 */
    void *semaphore;        /* 0x22C */
} Output;

extern const char D_002021D8[];
extern int func_0014A340(void **semaphore);
extern int func_0015BAA8(System *system, unsigned int *blockLength, int *blockCount);
extern int func_0015CE10(void *thread, const char *name, int (*entry)(void *), void *argument,
                         int priority, void *stack, int stackSize, int useSemaphore, int sleepTime);

int func_0016AE30(Output *self)
{
    int result;

    if (self->system->flags & 0x400000) self->useSemaphore = 1;
    if (self->useSemaphore) {
        result = func_0015CE10(self->thread, D_002021D8, 0, 0, 3, 0, 0x4000, 1, 0);
        if (result) return result;
        result = func_0014A340(&self->semaphore);
        if (result) return result;
    } else {
        unsigned int blockLength;
        int rate;
        float ms;

        result = func_0015BAA8(self->system, &blockLength, 0);
        if (result) return result;
        rate = self->system->rate;
        ms = (float)blockLength * 1000.0f / (float)rate;
        if (ms < 20.0f) {
            ms /= 3.0f;
            if (ms < 1.0f) ms = 1.0f;
        } else {
            ms = 10.0f;
        }
        result = func_0015CE10(self->thread, D_002021D8, 0, 0, 3, 0, 0x4000, 0, (int)ms);
        if (result) return result;
    }
    return 0;
}
