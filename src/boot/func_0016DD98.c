/* func_0016DD98 -- 220 bytes.
 *
 * A function of the boot executable at 0x0016DD98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases the object. Waits until field 0x10C is 0 or 2, calls func_0015AB28
 * with the system, frees the memory at 0x144 and the semaphore at 0x154, and
 * ends with func_0016F2A8, whose result is returned. Returns 78 when there is
 * no system, and 0 at once when func_0015AB28 returns an error.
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
    int ready[4];               /* 0x2A8 */
} Output;

typedef struct Sample {
    char pad_000[0x14];
    int format;                 /* 0x014 */
    unsigned int mode;          /* 0x018 */
    char pad_01C[8];
    unsigned int length;        /* 0x024 */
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

extern const char D_00202458[];

extern void func_00138FD8(void *pool, void *memory, const char *file, int line, int type);
extern int func_00149E38(int milliseconds);
extern int func_0014A1E8(void *semaphore);
extern int func_0015AB28(void *system, Sample *sample);
extern int func_0016F2A8(Sample *self, int argument);

int func_0016DD98(Sample *self, int argument)
{
    if (!self->system) return 78;
    while (self->openState != 0 && self->openState != 2) {
        func_00149E38(2);
    }
    if (func_0015AB28(self->system, self) != 0) return 0;
    if (self->memory) {
        func_00138FD8(self->output->pool, self->memory, D_00202458, 0, 0);
        self->memory = 0;
    }
    if (self->semaphore) {
        func_0014A1E8(self->semaphore);
        self->semaphore = 0;
    }
    return func_0016F2A8(self, argument);
}
