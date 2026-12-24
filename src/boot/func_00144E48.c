/* func_00144E48 -- 76 bytes.
 *
 * A function of the boot executable at 0x00144E48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Has method 33 of the first voice of a channel write its result to the
 * given place. Returns 37 without that place and 36, with a result of 0,
 * when the channel has no voice.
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

int func_00144E48(Channel *self, int *value)
{
    Real *real;
    if (!value) return 37;
    real = self->reals[0];
    if (!real) {
        *value = 0;
        return 36;
    }
    return real->methods[33].call((char *)real + real->methods[33].delta, value);
}
