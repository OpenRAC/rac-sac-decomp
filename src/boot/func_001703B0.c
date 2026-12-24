/* func_001703B0 -- 32 bytes.
 *
 * A function of the boot executable at 0x001703B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the loop count in two fields and returns 0, or returns 55 when the
 * state at 0x10C is not 0.
 */

typedef struct {
    char pad_000[0x34];
    int loopCount; /* 0x034 */
    char pad_038[0xD4];
    int state;     /* 0x10C */
    char pad_110[0x44];
    int loopsLeft; /* 0x154 */
} Stream;

int func_001703B0(Stream *self, int count)
{
    if (self->state) {
        return 55;
    }
    self->loopsLeft = count;
    self->loopCount = count;
    return 0;
}
