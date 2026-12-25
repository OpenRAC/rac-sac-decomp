/* func_0016DE78 -- 460 bytes.
 *
 * A function of the boot executable at 0x0016DE78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Locks a part of the sample for writing. Waits for one of the four transfer
 * buffers of the output to be ready, takes it, and returns its address and the
 * length, at most 16384 bytes. The second pointer and length are always 0.
 * Returns 0, or 37 when the offset or the length is out of range. The marks that
 * a buffer is ready are set by the message handler func_0016C028 while this
 * function waits for them, so they are volatile. As in the retail code, the
 * second pointer and length are tested for null only when the range is refused.
 * The results of the calls are not used.
 */

typedef struct Output {
    char pad_000[0x100];
    int unk_100;
    int unk_104;
    char pool[0x160];           /* 0x108 */
    unsigned char *buffers[4];  /* 0x268 */
    void *unk_278[4];           /* 0x278 */
    void *targets[4];           /* 0x288 */
    void *semaphores[4];        /* 0x298 */
    volatile int ready[4];      /* 0x2A8 */
} Output;

typedef struct Sample {
    char pad_000[0x14];
    int format;                 /* 0x014 */
    unsigned int mode;          /* 0x018 */
    char pad_01C[8];
    int length;                 /* 0x024 */
    unsigned int size;          /* 0x028 */
    char pad_02C[0x14];
    int channels;               /* 0x040 */
    char pad_044[0xA4];
    int unk_E8;
    char pad_0EC[8];
    char *system;               /* 0x0F4 */
    char pad_0F8[0x14];
    int openState;              /* 0x10C */
    char pad_110[0x20];
    const void *methods;        /* 0x130 */
    char pad_134[8];
    unsigned int lockLength;    /* 0x13C */
    unsigned int lockOffset;    /* 0x140 */
    void *memory;               /* 0x144 */
    unsigned int address;       /* 0x148 */
    int lockIndex;              /* 0x14C */
    Output *output;             /* 0x150 */
    void *semaphore;            /* 0x154 */
} Sample;

extern int func_00149E38(int milliseconds);
extern int func_0014A258(void *semaphore);
extern int func_0015D240(void *object, int enable);

int func_0016DE78(Sample *self, unsigned int offset, unsigned int length, void **ptr1, void **ptr2, unsigned int *length1, unsigned int *length2)
{
    int index;
    int i;

    if (offset >= self->size || length > self->size) {
        *ptr1 = 0;
        if (ptr2) *ptr2 = 0;
        *length1 = 0;
        if (length2) *length2 = 0;
        return 37;
    }
    if (self->semaphore) func_0014A258(self->semaphore);
    index = -1;
    do {
        for (i = 0; i < 4; i++) {
            if (self->output->ready[i]) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            func_0015D240(self->system + 0xE38, 1);
            func_00149E38(5);
            func_0015D240(self->system + 0xE38, 0);
        }
    } while (index == -1);
    func_0015D240(self->system + 0xE38, 1);
    func_0014A258(self->output->semaphores[index]);
    func_0015D240(self->system + 0xE38, 0);
    if (length > 16384) length = 16384;
    self->lockIndex = index;
    self->lockOffset = offset;
    self->lockLength = length;
    self->output->ready[index] = 0;
    *ptr1 = self->output->buffers[self->lockIndex];
    *length1 = length;
    *ptr2 = 0;
    *length2 = 0;
    return 0;
}
