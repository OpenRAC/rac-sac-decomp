/* func_001450E0 -- 112 bytes.
 *
 * A function of the boot executable at 0x001450E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls method 35 of a voice of a channel. With several voices the index
 * selects one of them, which is called with index 0; a single voice receives
 * the index itself. Returns 36 when the channel has no voice and 37 for an
 * index out of range.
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

int func_001450E0(Channel *self, int a, int b, int index)
{
    Real *real = self->reals[0];
    if (!real) return 36;
    if (self->realCount > 1) {
        if (index >= self->realCount || index < 0) return 37;
        real = self->reals[index];
        index = 0;
    }
    return real->methods[35].call((char *)real + real->methods[35].delta, a, b, index);
}
