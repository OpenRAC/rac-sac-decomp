/* func_00140810 -- 448 bytes.
 *
 * A function of the boot executable at 0x00140810; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Updates a channel for the given number of milliseconds. Counts down its
 * delay when flag 0x400 is set, computes its position factors, calls the first
 * virtual method of each voice, moves on in the list of marks, and calls
 * virtual method 10 of each voice with the time, unless the first voice has
 * flag 0x80. When flag 0x10 or a setting of the system asks for it, brings the
 * order of importance up to date and clears the flag. The third argument, which
 * the callers pass, is not used. Returns 0 or an error code, 36 when the channel
 * has no voice.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;

typedef struct Real {
    char pad_00[0x20];
    unsigned int flags;     /* 0x20 */
    char pad_24[0x28];
    Method *methods;        /* 0x4C */
} Real;

typedef struct System {
    char pad_000[0x594];
    int unk_594;            /* 0x594 */
} System;

typedef struct Channel {
    char pad_00[0x2C];
    System *system;         /* 0x2C */
    int realCount;          /* 0x30 */
    Real *reals[16];        /* 0x34 */
    unsigned int handle;    /* 0x74 */
    unsigned int flags;     /* 0x78 */
    char pad_7C[0x2C];
    unsigned int delay;     /* 0xA8 */
} Channel;

extern int func_0013EC58(Channel *channel);
extern int func_0013F228(Channel *self, int delta);
extern int func_001404C8(Channel *self, int search);

int func_00140810(Channel *self, int delta, int update)
{
    int result;
    int i;

    if (!self->reals[0]) return 36;
    if (self->flags & 0x100) return 0;
    if (self->delay && (self->flags & 0x400)) {
        if (self->delay <= delta) self->delay = 0;
        else self->delay -= delta;
    }
    result = func_0013F228(self, delta);
    if (result) return result;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        result = real->methods[1].call((char *)real + real->methods[1].delta);
        if (result) return result;
    }
    result = func_001404C8(self, 0);
    if (result) return result;
    if (self->reals[0] && (self->reals[0]->flags & 0x80)) return 0;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        result = real->methods[10].call((char *)real + real->methods[10].delta, delta);
        if (result) return result;
    }
    if ((self->flags & 0x10) || self->system->unk_594) {
        result = func_0013EC58(self);
        if (result) return result;
        self->flags &= 0xFFFFFFEF;
    }
    return 0;
}
