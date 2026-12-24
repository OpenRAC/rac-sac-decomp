/* func_00141340 -- 364 bytes.
 *
 * A function of the boot executable at 0x00141340; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a pair of values of a channel, chosen by the second argument: 0 keeps
 * only the first value, 1 to 3 keep both and tell the voices, and 3 also sets
 * flag 0x200. Returns 36 when the channel has no voice, 37 for any other
 * choice, otherwise the first error of a voice or 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
typedef struct Real {
    char pad_00[0x4C];
    Method *methods;
} Real;
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    char pad_7C[0x2C];
    unsigned int unk_A8;
    char pad_AC[4];
    unsigned int unk_B0;
    unsigned int unk_B4;
    unsigned int unk_B8;
    unsigned int unk_BC;
    unsigned int unk_C0;
    unsigned int unk_C4;
} Channel;

int func_00141340(Channel *self, int which, unsigned int high, unsigned int low)
{
    int i;
    int result = 0;
    if (!self->reals[0]) return 36;
    if (which == 0) {
        self->unk_A8 = high;
    } else if (which == 1) {
        self->unk_B4 = high;
        self->unk_B0 = low;
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            int error = real->methods[18].call((char *)real + real->methods[18].delta);
            if (!result) result = error;
        }
    } else if (which == 2) {
        self->unk_BC = high;
        self->unk_B8 = low;
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            int error = real->methods[18].call((char *)real + real->methods[18].delta);
            if (!result) result = error;
        }
    } else if (which == 3) {
        self->unk_C4 = high;
        self->unk_C0 = low;
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            int error = real->methods[18].call((char *)real + real->methods[18].delta);
            if (!result) result = error;
        }
        self->flags |= 0x200;
    } else {
        return 37;
    }
    return result;
}
