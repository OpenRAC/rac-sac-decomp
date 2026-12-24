/* func_0016DD50 -- 68 bytes.
 *
 * A function of the boot executable at 0x0016DD50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the object: calls the constructor func_0016F268, sets the table
 * of methods at offset 0x130 and clears four fields. Returns the object.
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

extern const char D_00202478[];

extern Sample *func_0016F268(Sample *self);

Sample *func_0016DD50(Sample *self)
{
    func_0016F268(self);
    self->methods = D_00202478;
    self->memory = 0;
    self->lockOffset = 0;
    self->lockLength = 0;
    self->unk_E8 = 0;
    return self;
}
