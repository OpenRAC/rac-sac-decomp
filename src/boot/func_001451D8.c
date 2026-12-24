/* func_001451D8 -- 72 bytes.
 *
 * A function of the boot executable at 0x001451D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls method 36 of the first voice of a channel with the given arguments.
 * Returns 37 when the first of them is null and 36 when the channel has no
 * voice.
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
    char pad_00[0x34];
    Real *reals[16];
} Channel;

int func_001451D8(Channel *self, int *value)
{
    Real *real;
    if (!value) return 37;
    real = self->reals[0];
    if (!real) return 36;
    return real->methods[36].call((char *)real + real->methods[36].delta, value);
}
