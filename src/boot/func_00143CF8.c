/* func_00143CF8 -- 252 bytes.
 *
 * A function of the boot executable at 0x00143CF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Lists the voices of a channel and their number. When the first voice is a
 * group of voices, its own list is returned. Each result is optional.
 */

typedef struct Real Real;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
struct Real {
    char pad_00[0x4C];
    Method *methods;
    char pad_50[0x34];
    int count;
    Real *items[1];
};
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[17];
} Channel;

int func_00143CF8(Channel *self, Real **items, int *count)
{
    Real *real = self->reals[0];
    if (real->methods[2].call((char *)real + real->methods[2].delta)) {
        Real *sub = self->reals[0];
        if (items) {
            int i;
            for (i = 0; i < sub->count; i++) items[i] = sub->items[i];
        }
        if (count) *count = sub->count;
    } else {
        if (items) {
            int i;
            for (i = 0; i < self->realCount; i++) items[i] = self->reals[i];
        }
        if (count) *count = self->realCount;
    }
    return 0;
}
