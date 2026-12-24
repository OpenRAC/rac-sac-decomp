/* func_0016DAB8 -- 660 bytes.
 *
 * A function of the boot executable at 0x0016DAB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finishes the writing of a block of sample data. Marks byte 1 of each 16-byte
 * unit of the locked buffer: with bit 0x80 of the mode it becomes 2, otherwise
 * bit 2 is added where bit 1 is set and the byte becomes 2 elsewhere. The last
 * unit of the sample also gets bit 1. Then a 32-byte request is filled, copied
 * into a second one and passed on with the buffer. The semaphore of the buffer and,
 * if there is one, that of the sample are released on an error (43, 37 or the
 * result of the call); on success only the latter is, and 0 is returned.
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

typedef struct Request {
    unsigned int address;       /* 0x00 */
    void *target;               /* 0x04 */
    unsigned int length;        /* 0x08 */
    int unk_0C;
    int index;                  /* 0x10 */
    int unk_14[3];
} Request;                      /* 0x20 */

extern int func_0014A2C0(void *semaphore);
extern int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format);
extern int func_00174988(int mode, int command, const void *input, int size, void *source, void *target, unsigned int length, int wait);
extern void *func_001848AC(void *to, int value, unsigned int size);
extern void func_00190FE0(int mode);

static __inline__ void ReleaseLock(Sample *self)
{
    func_0014A2C0(self->output->semaphores[self->lockIndex]);
    if (self->semaphore) func_0014A2C0(self->semaphore);
}

int func_0016DAB8(Sample *self)
{
    unsigned int bytes;
    unsigned int i;
    unsigned char *buffer;
    void *target;
    int result;
    Request packet;
    Request request;

    func_00152170(self->length, &bytes, self->channels, self->format);
    if (!self->memory) {
        ReleaseLock(self);
        return 43;
    }
    buffer = self->output->buffers[self->lockIndex];
    if (!buffer) {
        ReleaseLock(self);
        return 37;
    }
    target = self->output->targets[self->lockIndex];
    if (!target) {
        ReleaseLock(self);
        return 37;
    }
    if (self->mode & 0x80) {
        for (i = 0; i < self->lockLength; i += 16) {
            buffer[i + 1] = 2;
        }
    } else {
        for (i = 0; i < self->lockLength; i += 16) {
            if (buffer[i + 1] & 1) {
                buffer[i + 1] |= 2;
            } else {
                buffer[i + 1] = 2;
            }
        }
    }
    if (self->lockOffset + self->lockLength >= bytes) {
        buffer[self->lockLength - 15] |= 1;
    }
    func_00190FE0(0);
    func_001848AC(&request, 0, sizeof(request));
    request.address = self->address + self->lockOffset;
    request.target = target;
    request.length = self->lockLength;
    request.unk_0C = self->output->unk_100;
    request.index = self->lockIndex;
    packet = request;
    result = func_00174988(0, 7, &packet, sizeof(packet), buffer, target, self->lockLength, 0);
    if (result) {
        ReleaseLock(self);
        return result;
    }
    if (self->semaphore) func_0014A2C0(self->semaphore);
    return 0;
}
