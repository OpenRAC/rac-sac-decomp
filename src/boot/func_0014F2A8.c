/* func_0014F2A8 -- 1804 bytes.
 *
 * A function of the boot executable at 0x0014F2A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases a sound. It returns 36 when the release has already begun.
 * It waits until the sound is neither opening nor busy, takes it off the
 * system, frees the sync points, the stream channel, the sub-sounds, the
 * codec and the other memory it owns, removes it from its parent and takes
 * it out of its lists. Data shared with the parent is left to the parent.
 * When the second argument is set and field_84 is 0 the sound itself is
 * freed too. The test of the parent that follows the test for no parent is
 * repeated in the original code.
 * The system is tested for null after it was already read through, as
 * in the original code.
 */

typedef struct Sound Sound;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    struct Node *prev;      /* 0x04 */
    void *data;             /* 0x08 */
} Node;

typedef struct {
    short offset;           /* 0x00 */
    short index;            /* 0x02 */
    int (*fn)();            /* 0x04 */
} Method;

typedef struct {
    int field_00;
    void *pool;             /* 0x04 */
} Global;

typedef struct {
    char pad_000[0x1C];
    int flags;              /* 0x01C */
    char pad_020[0x938];
    void *lock_958;         /* 0x958 */
    char pad_95C[0x4D8];
    void *lock_E34;         /* 0xE34 */
} System;

typedef struct {
    char pad_00[0x18];
    const Method *table;    /* 0x18 */
    char pad_1C[0xE0];
    void *field_FC;         /* 0xFC */
} Codec;

typedef struct {
    char pad_00[0x5C];
    int finished;           /* 0x5C */
} Stream;

struct Sound {
    Node node;              /* 0x000 */
    char pad_00C[0x10];
    void *name;             /* 0x01C */
    char pad_020[0x18];
    int flags;              /* 0x038 */
    Codec *codec;           /* 0x03C */
    char pad_040[0x40];
    Sound **subSounds;      /* 0x080 */
    void *field_84;         /* 0x084 */
    int subSoundCount;      /* 0x088 */
    int subSoundsUsed;      /* 0x08C */
    Sound *parent;          /* 0x090 */
    int field_94;
    void *field_98;         /* 0x098 */
    char pad_09C[0x58];
    System *system;         /* 0x0F4 */
    char pad_0F8[0x08];
    void **syncPoints;      /* 0x100 */
    void *syncPointEnd;     /* 0x104 */
    void *field_108;        /* 0x108 */
    int openState;          /* 0x10C */
    int field_110;
    Node node_114;          /* 0x114 */
    char pad_120[0x10];
    const Method *table;    /* 0x130 */
    int field_134;
    Node node_138;          /* 0x138 */
    Stream *stream;         /* 0x144 */
    Sound *sample;          /* 0x148 */
};

typedef struct {
    void *section;          /* 0x00 */
    int entered;            /* 0x04 */
} Lock;

extern Global *D_001B7E50;
extern void *D_001B7E8C;
extern const char D_002011D0[];

extern void func_00138FD8(void *pool, void *memory, const char *file, int line, int flags);
extern int func_00149E38(int milliseconds);
extern int func_0014A258(void *section);
extern int func_0014A2C0(void *section);
extern void func_00152540(Lock *lock);
extern int func_00152D40(Sound *self, void *point, int flag);
extern int func_0015AB28(System *system, Sound *sound);
extern int func_00169180(void *object);

#define FREE(memory, line) func_00138FD8(D_001B7E50->pool, memory, D_002011D0, line, 0)

static __inline__ void Lock_Enter(Lock *lock)
{
    func_0014A258(lock->section);
    lock->entered = 1;
}

static __inline__ void Lock_Leave(Lock *lock)
{
    if (lock->entered) func_00152540(lock);
}

static __inline__ int Node_IsAlone(Node *node)
{
    return node->next == node && node->prev == node;
}

static __inline__ void Node_Remove(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

static __inline__ int IsThreaded(System *system)
{
    return !(system->flags & 1);
}

static __inline__ int Sound_IsStream(Sound *sound)
{
    return sound->table[3].fn((char *)sound + sound->table[3].offset);
}

static __inline__ int Sound_Release(Sound *sound, int freeThis)
{
    return sound->table[6].fn((char *)sound + sound->table[6].offset, freeThis);
}

int func_0014F2A8(Sound *self, int freeThis)
{
    Lock lock;
    Codec *codec;
    Stream *stream;
    void *field_108;

    lock.section = self->system->lock_958;
    lock.entered = 0;
    if (self->flags & 0x20) {
        Lock_Leave(&lock);
        return 36;
    }
    self->flags |= 0x20;

    while ((self->openState != 0 && self->openState != 2) || (self->flags & 1)) {
        func_00149E38(2);
    }

    if (self->codec && self->codec->field_FC) func_00169180(self->codec->field_FC);

    if (self->system) {
        int result = func_0015AB28(self->system, self);
        if (result) {
            Lock_Leave(&lock);
            return result;
        }
    }

    if (Sound_IsStream(self) && (self->flags & 6) == 2) Lock_Enter(&lock);

    if (self->syncPoints) {
        void *point;

        while ((point = *self->syncPoints) != self->syncPointEnd) {
            func_00152D40(self, point, 1);
        }
        FREE(self->syncPoints, 718);
        self->syncPoints = 0;
        self->syncPointEnd = 0;
    }

    codec = self->codec;
    field_108 = self->field_108;
    stream = 0;

    if (Sound_IsStream(self) && self->codec &&
        (!self->parent || self->parent == self ||
         (self->parent && self->codec != self->parent->codec))) {
        if (self->stream) {
            self->stream->finished = 1;
            if (!(self->flags & 4)) self->flags |= 0x40;
        }
        if (IsThreaded(self->system)) {
            if (!Node_IsAlone(&self->node_138)) {
                while (!(self->flags & 0x40)) func_00149E38(2);
            }
        }
        func_0014A258(self->system->lock_E34);
        Node_Remove(&self->node_138);
        func_0014A2C0(self->system->lock_E34);

        stream = self->stream;
        if (self->sample) {
            self->sample->codec = 0;
            Sound_Release(self->sample, 1);
            self->sample = 0;
        }
    }

    if (self->subSoundCount && self->subSounds) {
        if (self->subSoundsUsed) {
            int i;

            for (i = 0; i < self->subSoundCount; i++) {
                if (self->subSounds[i]) {
                    if (self->subSounds[i]->codec == codec) self->subSounds[i]->codec = 0;
                    if (self->subSounds[i]->field_108 == field_108) self->subSounds[i]->field_108 = 0;
                    if (Sound_IsStream(self->subSounds[i])) {
                        if (self->subSounds[i]->stream == stream) self->subSounds[i]->stream = 0;
                    }
                    if (self->subSounds[i]->field_84) {
                        int j;

                        for (j = i + 1; j < self->subSoundCount; j++) {
                            if (self->subSounds[j] == self->subSounds[i]) self->subSounds[j] = 0;
                        }
                    }
                    Sound_Release(self->subSounds[i], 1);
                    self->subSounds[i] = 0;
                }
            }
        }
        FREE(self->subSounds, 842);
        self->subSounds = 0;
        if (self->field_84) {
            FREE(self->field_84, 847);
            self->field_84 = 0;
        }
    }

    if (self->codec &&
        (!self->parent || self->parent == self ||
         (self->parent && self->codec != self->parent->codec))) {
        self->codec->table[1].fn((char *)self->codec + self->codec->table[1].offset);
        self->codec = 0;
    }

    if (Sound_IsStream(self)) {
        if (self->parent && self->parent->stream == self->stream) self->stream = 0;
        if (self->stream) {
            FREE(self->stream, 879);
            self->stream = 0;
        }
    }

    if (self->field_108) {
        if (!self->parent || self->parent->field_108 != self->field_108) {
            FREE(self->field_108, 889);
        }
        self->field_108 = 0;
    }

    if (self->parent) {
        int i;

        for (i = 0; i < self->parent->subSoundCount; i++) {
            if (self->parent->subSounds && self->parent->subSounds[i] == self) {
                self->parent->table[20].fn(
                    (char *)self->parent + self->parent->table[20].offset, i, 0);
                break;
            }
        }
    }

    if (self->field_98) {
        FREE(self->field_98, 914);
        self->field_98 = 0;
    }
    if (self->name) {
        FREE(self->name, 921);
        self->name = 0;
    }

    func_0014A258(D_001B7E8C);
    Node_Remove(&self->node);
    Node_Remove(&self->node_114);
    func_0014A2C0(D_001B7E8C);

    if (freeThis && !self->field_84) FREE(self, 936);

    Lock_Leave(&lock);
    return 0;
}
