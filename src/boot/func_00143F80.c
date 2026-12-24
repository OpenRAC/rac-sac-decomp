/* func_00143F80 -- 116 bytes.
 *
 * A function of the boot executable at 0x00143F80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tells whether the flag 1 of a channel is set. When it is not, but the flag
 * 0x200 is, method 14 of the first voice gives the answer. Returns 37 without a
 * place for the result, 36 for a channel without a voice, otherwise the result
 * of the method or 0.
 */

typedef struct Real Real;
typedef struct Method {
    short delta;
    short index;
    int (*call)(Real *self, int *out);
} Method;
struct Real {
    char pad_00[0x4C];
    Method *methods;
};
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x4];
    unsigned int flags;
} Channel;

int func_00143F80(Channel *self, int *out)
{
    if (!out) return 37;
    if (!self->reals[0]) return 36;
    *out = self->flags & 1;
    if (*out) return 0;
    if (self->flags & 0x200) {
        Real *real = self->reals[0];
        int result = real->methods[14].call((Real *)((char *)real + real->methods[14].delta), out);
        if (result) return result;
    }
    return 0;
}
