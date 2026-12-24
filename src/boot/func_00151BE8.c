/* func_00151BE8 -- 544 bytes.
 *
 * A function of the boot executable at 0x00151BE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Selects a numbered part of a sound. When the id reported by func_00149F08
 * is the one kept in the system and the third argument is zero, the number is
 * stored and func_0015AB28 is called first, which can be all that is needed.
 * Otherwise the source object describes the part and the description is copied
 * to the sound: name, format, channels, rate, length and loop range. A lock
 * taken on the way is released before every return. Returns the source's error
 * or 0.
 * The original code tests the source for null when it passes the address of
 * its part at offset 0x1C, although it has already read through it.
 */

typedef struct {
    short delta;
    short index;
    int (*func)();
} VirtualEntry;

typedef struct {
    char name[0x100];
    int format;             /* 0x100 */
    int channels;           /* 0x104 */
    int rate;               /* 0x108 */
    int field_10C;
    unsigned int length;    /* 0x110 */
    int field_114;
    unsigned int loopStart; /* 0x118 */
    unsigned int loopEnd;   /* 0x11C */
    int field_120;
    int field_124;
    int field_128;
    int field_12C;
} Description;

typedef struct {
    char pad_00[0x1C];
    int state[22];     /* 0x1C */
    int (*describe)(); /* 0x74 */
} Source;

typedef struct {
    char pad_000[0x18];
    int id;              /* 0x018 */
    char pad_01C[0xE14];
    void *lock;          /* 0xE30 */
} System;

typedef struct {
    char pad_00[0x5C];
    int field_5C;
} Attached;

typedef struct Sound {
    char pad_000[0x14];
    int format;              /* 0x014 */
    unsigned int mode;       /* 0x018 */
    char *name;              /* 0x01C */
    int field_20;
    unsigned int length;     /* 0x024 */
    int field_28;
    unsigned int loopStart;  /* 0x02C */
    unsigned int loopLength; /* 0x030 */
    int field_34;
    unsigned int flags;      /* 0x038 */
    Source *source;          /* 0x03C */
    int channels;            /* 0x040 */
    int field_44;
    float rate;              /* 0x048 */
    int field_4C[2];
    int field_54;
    char pad_058[0x38];
    struct Sound *parent;    /* 0x090 */
    int part;                /* 0x094 */
    char pad_098[0x5C];
    System *system;          /* 0x0F4 */
    char pad_0F8[0x38];
    VirtualEntry *vtable;    /* 0x130 */
    char pad_134[0x10];
    Attached *attached;      /* 0x144 */
    struct Sound *sample;    /* 0x148 */
} Sound;

typedef struct {
    void *lock;
    int entered;
} LockGuard;

extern int func_00149F08(int *id);
extern int func_0014A258(void *lock);
extern void func_00152540(LockGuard *guard);
extern char *func_001532E8(char *to, const char *from);
extern int func_0015AB28(System *system, Sound *sound);

static __inline__ void InitGuard(LockGuard *guard, void *lock)
{
    guard->lock = lock;
    guard->entered = 0;
}

static __inline__ void EnterGuard(LockGuard *guard)
{
    func_0014A258(guard->lock);
    guard->entered = 1;
}

static __inline__ void EndGuard(LockGuard *guard)
{
    if (guard->entered) {
        func_00152540(guard);
    }
}

int func_00151BE8(Sound *self, int part, int immediate)
{
    Description description;
    LockGuard guard;
    int id;
    int result;

    InitGuard(&guard, self->system->lock);
    func_00149F08(&id);
    if (id == self->system->id && !immediate) {
        self->part = part;
        func_0015AB28(self->system, self);
        if ((self->mode & 0x10000) &&
            self->vtable[3].func((char *)self + self->vtable[3].delta)) {
            EndGuard(&guard);
            return 0;
        }
    }

    if (self->vtable[3].func((char *)self + self->vtable[3].delta) && (self->flags & 4)) {
        if (!(self->flags & 8)) {
            EnterGuard(&guard);
        }
        self->attached->field_5C = 0;
    }

    self->flags &= ~0x48;
    self->flags &= ~4;
    if (self->parent) {
        self->parent->flags &= ~0x48;
    }

    self->part = part;
    result = self->source->describe(self->source ? self->source->state : 0, part, &description);
    if (result) {
        EndGuard(&guard);
        return result;
    }

    if (self->name) {
        func_001532E8(self->name, description.name);
    }
    self->format = description.format;
    self->channels = description.channels;
    self->rate = description.rate;
    self->field_54 = description.field_124;
    self->loopStart = description.loopStart;
    self->loopLength = description.loopEnd - description.loopStart + 1;
    self->length = description.length;
    self->vtable[43].func((char *)self + self->vtable[43].delta, description.loopStart, 2,
                          description.loopEnd, 2);
    if (self->vtable[3].func((char *)self + self->vtable[3].delta)) {
        self->sample->field_54 = description.field_124;
    }
    EndGuard(&guard);
    return 0;
}
