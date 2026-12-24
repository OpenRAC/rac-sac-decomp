/* func_00141B40 -- 296 bytes.
 *
 * A function of the boot executable at 0x00141B40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets or clears the mute flag of a channel. When the channel itself or any
 * group above it is muted, a second flag is set and every real voice gets the
 * volume 0 through its method 15. Otherwise that flag is cleared and the
 * volume is applied again. Returns 36 when the channel has no voice, else the
 * first error code.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, float volume);
} Method;
typedef struct Real {
    char pad_00[0x4C];
    Method *methods;
} Real;
typedef struct Group {
    char pad_00[0x20];
    struct Group *parent;
    char pad_24[0x38];
    int muted;
} Group;
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    char pad_7C[0x14];
    Group *group;
    char pad_94[0x38];
    float volume;
} Channel;
extern int func_0013EC58(Channel *self);
extern int func_00140FC0(Channel *self, float volume, int update);

int func_00141B40(Channel *self, int muted)
{
    int result = 0;
    int i;
    Group *group;
    if (!self->reals[0]) return 36;
    if (muted) self->flags |= 2;
    else self->flags &= ~2;
    group = self->group;
    do {
        if (group->muted) {
            muted = 1;
            break;
        }
        group = group->parent;
    } while (group);
    if (muted) {
        self->flags |= 8;
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            int error = real->methods[15].call((char *)real + real->methods[15].delta, 0.0f);
            if (!result) result = error;
        }
        if (result) return result;
        result = func_0013EC58(self);
    } else {
        self->flags &= ~8;
        result = func_00140FC0(self, self->volume, 1);
    }
    return result;
}
