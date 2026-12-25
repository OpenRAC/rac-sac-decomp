/* func_00161310 -- 1460 bytes.
 *
 * A function of the boot executable at 0x00161310; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Updates a channel that is made of several real channels. Applies a position
 * requested in field_7C, reads the position of the first real channel, calls
 * func_0016F858 for one block after another while field_68 and field_6C are at
 * least one block apart, and advances the position with its wrap and end
 * handling. The lock of the system is released around func_00170230 and
 * func_0016F858, while the distance of field_68 and field_6C is tested, and for
 * the rest of the function once that test ends the loop. The results of
 * func_0016FE50, of the lock calls and of method 13 are not used. Returns 0,
 * 55 when the sound is in a state other than 0 and 7, or the first error; the
 * result 22 of func_00170230 and func_0016F858 is not an error. The flag at
 * 0x5C is volatile because func_001618C8, which stops a channel, also sets it,
 * and does so before it takes the lock.
 */

typedef struct Method {
    short offset;                /* 0x00 */
    short index;                 /* 0x02 */
    int (*call)();               /* 0x04 */
} Method;

typedef struct System {
    char pad_000[0xE2C];
    void *lock;                  /* 0xE2C */
} System;

typedef struct Owner {
    char pad_000[0x284];
    int result;                  /* 0x284 */
} Owner;

typedef struct Sound {
    char pad_000[0x24];
    unsigned int length;         /* 0x024 */
    char pad_028[0x10];
    int flags;                   /* 0x038 */
    char pad_03C[0xCC];
    Owner *owner;                /* 0x108 */
    int state;                   /* 0x10C */
    char pad_110[0x38];
    struct Sound *sample;        /* 0x148 */
    int unk_14C;
    unsigned int field_150;      /* 0x150 */
} Sound;

typedef struct Channel {
    System *system;              /* 0x00 */
    char pad_04[0x10];
    Sound *sound;                /* 0x14 */
    int unk_18;
    int field_1C;                /* 0x1C */
    unsigned int flags;          /* 0x20 */
    int unk_24;
    unsigned int position;       /* 0x28 */
    int unk_2C;
    int field_30;                /* 0x30 */
    unsigned int field_34;       /* 0x34 */
    unsigned int field_38;       /* 0x38 */
    char pad_3C[0x10];
    Method *methods;             /* 0x4C */
    char pad_50[0xC];
    volatile int finished;       /* 0x5C: also set by func_001618C8 */
    unsigned int field_60;       /* 0x60 */
    unsigned int field_64;       /* 0x64 */
    unsigned int field_68;       /* 0x68 */
    unsigned int field_6C;       /* 0x6C */
    char pad_70[0xC];
    unsigned int field_7C;       /* 0x7C */
    int field_80;                /* 0x80 */
    int realCount;               /* 0x84 */
    struct Channel *real[16];    /* 0x88 */
} Channel;

typedef struct Guard {
    void *lock;                  /* 0x00 */
    int locked;                  /* 0x04 */
} Guard;

extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern void func_00152540(Guard *guard);
extern int func_0016F858(Sound *sound, unsigned int offset, unsigned int length,
                         unsigned int *read, int nested);
extern int func_0016FE50(Sound *sound, unsigned int position, int unit);
extern int func_00170230(Sound *sound);

static __inline__ void Enter(Guard *guard)
{
    func_0014A258(guard->lock);
    guard->locked = 1;
}

static __inline__ void Leave(Guard *guard)
{
    func_0014A2C0(guard->lock);
    guard->locked = 0;
}

static __inline__ void OpenGuard(Guard *guard, void *lock)
{
    guard->locked = 0;
    guard->lock = lock;
    Enter(guard);
}

static __inline__ void CloseGuard(Guard *guard)
{
    if (guard->locked) func_00152540(guard);
}

static __inline__ void StopReal(Channel *self)
{
    int i;

    for (i = 0; i < self->realCount; i++) {
        Channel *real = self->real[i];

        if (real) real->methods[13].call((char *)real + real->methods[13].offset, 1);
    }
}

static __inline__ void Fail(Channel *self, Sound *sound, int result)
{
    StopReal(self);
    sound->state = 2;
    if (sound->owner) sound->owner->result = result;
    self->finished = 1;
}

int func_00161310(Channel *self)
{
    Guard guard;
    int playing;
    int result = 0;
    unsigned int position = 0;
    Sound *sound;
    Sound *sample;
    int delta;
    unsigned int end;

    OpenGuard(&guard, self->system->lock);
    sound = self->sound;
    if (!sound) {
        CloseGuard(&guard);
        return 0;
    }
    sample = sound->sample;
    if (sound->state != 0 && sound->state != 7) {
        CloseGuard(&guard);
        return 55;
    }
    if (self->flags & 0x80) {
        CloseGuard(&guard);
        return 0;
    }
    sound->flags |= 4;
    if (self->real[0]) {
        Channel *real = self->real[0];

        result = real->methods[32].call((char *)real + real->methods[32].offset, &playing, 0);
        if (result) {
            CloseGuard(&guard);
            return result;
        }
        if (!playing) self->finished = 1;
    }
    if (self->finished) {
        sound->flags |= 8;
        CloseGuard(&guard);
        return 0;
    }
    if (self->field_7C != 0xFFFFFFFF) {
        int refill = (self->real[0]->flags & 0x4000) != 0;

        self->real[0]->flags &= ~0x4000;
        func_0016FE50(sound, self->field_7C, self->field_80);
        self->position = self->field_7C;
        self->field_7C = 0xFFFFFFFF;
        if (refill) {
            self->field_60 = 0;
            self->field_64 = 0;
            self->field_6C = 0;
            self->field_68 = 0;
            Leave(&guard);
            result = func_00170230(sound);
            Enter(&guard);
        }
        if (result && result != 22) {
            Fail(self, sound, result);
            CloseGuard(&guard);
            return result;
        }
        sound->state = 0;
    }
    if (self->real[0]) {
        Channel *real = self->real[0];
        Channel *source;

        result = real->methods[11].call((char *)real + real->methods[11].offset);
        if (result) {
            CloseGuard(&guard);
            return result;
        }
        source = self->real[0];
        result = source->methods[23].call((char *)source + source->methods[23].offset, &position, 2);
        if (result) {
            CloseGuard(&guard);
            return result;
        }
    }
    Leave(&guard);
    while ((self->field_68 > self->field_6C && self->field_68 - self->field_6C >= sound->field_150) ||
           (self->field_68 && self->field_68 < self->field_6C &&
            self->field_6C - self->field_68 >= sound->field_150)) {
        unsigned int length;

        Enter(&guard);
        if (self->flags & 0x80) break;
        length = sound->field_150;
        if (self->field_64 > sample->length) {
            length = 0;
        } else if (self->field_64 + length > sample->length) {
            length = sample->length - self->field_64;
        }
        Leave(&guard);
        result = func_0016F858(sound, self->field_64, length, 0, 0);
        Enter(&guard);
        if (result && result != 22) {
            Fail(self, sound, result);
            CloseGuard(&guard);
            return result;
        }
        sound->flags |= 0x10;
        self->field_64 += length;
        if (self->field_64 >= sample->length) self->field_64 -= sample->length;
        self->field_6C += length;
        Leave(&guard);
    }
    delta = position - self->field_60;
    if (delta < 0) delta += sample->length;
    if (delta < 0) delta = 0;
    if (self->field_34 + self->field_38 > sound->length) {
        self->field_38 = sound->length - self->field_34;
    }
    if ((self->field_1C & 2) && self->field_30) {
        end = self->field_34 + self->field_38 - 1;
    } else {
        end = sound->length - 1;
    }
    self->position += delta;
    if (self->position > end) {
        if (((self->field_1C & 2) && self->field_30) || sound->length == 0xFFFFFFFF) {
            self->position -= self->field_38;
            if (self->field_30 > 0) self->field_30--;
        } else if (sound->flags & 8) {
            self->position = sound->length;
            StopReal(self);
            self->finished = 1;
        }
    }
    self->field_68 += delta;
    self->field_60 = position;
    CloseGuard(&guard);
    return 0;
}
