/* func_001403E0 -- 232 bytes.
 *
 * A function of the boot executable at 0x001403E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the real voices of a channel: calls their start method, then clears
 * two flags and sets one in each. At the end clears a flag of the channel
 * itself. Returns 36 when the channel has no voice, or the error code of a
 * start method that fails. The game reads and writes the flags of a voice
 * again for each of the three changes.
 */

typedef struct Real Real;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
struct Real {
    char pad_00[0x20];
    int flags;
    char pad_24[0x28];
    Method *methods;
};
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[17];
    int flags;
} Channel;

int func_001403E0(Channel *self)
{
    int i;
    if (!self->reals[0]) return 36;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int result = real->methods[9].call((char *)real + real->methods[9].delta);
        if (result) return result;
        self->reals[i]->flags &= 0xFFFFFF7F;
        self->reals[i]->flags &= 0xFFFFFFEF;
        self->reals[i]->flags |= 0x40;
    }
    self->flags &= 0xFFFFFBFF;
    return 0;
}
