/* func_00140E58 -- 360 bytes.
 *
 * A function of the boot executable at 0x00140E58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Pauses a channel or lets it go on. Ending the pause also starts a channel
 * whose start was waiting (flag 0x100). The voices are then told the state,
 * which is paused as well when a group above the channel is. Returns 36 when
 * the channel has no voice, otherwise the first error of a voice or 0.
 */

typedef struct Real Real;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int paused);
} Method;
struct Real {
    char pad_00[0x20];
    unsigned int flags;
    char pad_24[0x28];
    Method *methods;
};
typedef struct Group Group;
struct Group {
    char pad_00[0x20];
    Group *parent;
    char pad_24[0x3C];
    int paused;
};
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    char pad_7C[0x14];
    Group *group;
} Channel;

extern int func_0013EC58(Channel *self);
extern int func_001452C0(Channel *self, int *mode);
extern int func_00140810(Channel *self, int a, int b);

int func_00140E58(Channel *self, int paused)
{
    int i;
    int result = 0;
    Group *group;
    if (!self->reals[0]) return 36;
    if (paused) {
        self->flags |= 1;
    } else {
        self->flags &= 0xFFFFFFFE;
        if (self->flags & 0x100) {
            int mode = 0;
            self->flags &= 0xFFFFFEFF;
            func_0013EC58(self);
            func_001452C0(self, &mode);
            if (mode & 0x10) func_00140810(self, 0, 1);
        }
    }
    group = self->group;
    do {
        if (group->paused) {
            paused = 1;
            break;
        }
        group = group->parent;
    } while (group);
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int error = real->methods[13].call((char *)real + real->methods[13].delta, paused);
        if (!result) result = error;
        if (paused) {
            self->reals[i]->flags |= 0x20;
        } else {
            self->reals[i]->flags &= 0xFFFFFFDF;
        }
    }
    return result;
}
