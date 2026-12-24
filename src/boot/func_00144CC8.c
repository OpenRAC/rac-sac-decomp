/* func_00144CC8 -- 160 bytes.
 *
 * A function of the boot executable at 0x00144CC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls method 30 of every voice of a channel with the given value. Returns
 * 36 when the channel has no voice, otherwise the first result that is not
 * 0, or 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Real {
    char pad_00[0x4C];
    Method *methods;
} Real;
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
} Channel;

int func_00144CC8(Channel *self, int value)
{
    int result = 0;
    int i;
    if (!self->reals[0]) return 36;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int r = real->methods[30].call((char *)real + real->methods[30].delta, value);
        if (!result) result = r;
    }
    return result;
}
