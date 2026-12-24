/* func_00143F20 -- 60 bytes.
 *
 * A function of the boot executable at 0x00143F20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls method 11 of the first voice of a channel and returns its result, or
 * 36 when the channel has no voice.
 */

typedef struct Real Real;
typedef struct Method {
    short delta;
    short index;
    int (*call)(Real *self);
} Method;
struct Real {
    char pad_00[0x4C];
    Method *methods;
};
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
} Channel;

int func_00143F20(Channel *self)
{
    Real *real = self->reals[0];
    if (!real) return 36;
    return real->methods[11].call((Real *)((char *)real + real->methods[11].delta));
}
