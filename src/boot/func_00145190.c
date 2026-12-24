/* func_00145190 -- 72 bytes.
 *
 * A function of the boot executable at 0x00145190; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls method 23 of the first voice of a channel with the given arguments.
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

int func_00145190(Channel *self, int *value, int option)
{
    Real *real;
    if (!value) return 37;
    real = self->reals[0];
    if (!real) return 36;
    return real->methods[23].call((char *)real + real->methods[23].delta, value, option);
}
