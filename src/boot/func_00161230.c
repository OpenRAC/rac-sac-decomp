/* func_00161230 -- 224 bytes.
 *
 * A function of the boot executable at 0x00161230; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls method 9 of every real channel of a channel and, as long as that
 * succeeds, clears the flags 0x80 and 0x10 and sets the flag 0x40 of the real
 * channel. Returns the last result, or 36 without a first real channel. The
 * original code stores the flags once for every flag it changes.
 */

typedef struct Method {
    short offset;    /* 0x00 */
    short index;     /* 0x02 */
    int (*call)();   /* 0x04 */
} Method;

typedef struct Channel {
    char pad_00[0x20];
    unsigned int flags;        /* 0x20 */
    char pad_24[0x28];
    Method *methods;           /* 0x4C */
    char pad_50[0x34];
    int realCount;             /* 0x84 */
    struct Channel *real[16];  /* 0x88 */
} Channel;

int func_00161230(Channel *self)
{
    int result = 0;
    int i;

    if (!self->real[0]) return 36;
    for (i = 0; i < self->realCount; i++) {
        result = self->real[i]->methods[9].call((char *)self->real[i] + self->real[i]->methods[9].offset);
        if (result) return result;
        self->real[i]->flags &= ~0x80;
        self->real[i]->flags &= ~0x10;
        self->real[i]->flags |= 0x40;
    }
    return result;
}
