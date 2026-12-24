/* func_0014FEE0 -- 536 bytes.
 *
 * A function of the boot executable at 0x0014FEE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the sub-sound at an index of the sound. It returns 37 for a bad
 * index or without a place for the result, and 55 while the sub-sound of a
 * sound with mode bit 0x10000 is still being moved to. For such a sound,
 * when the sub-sound is a stream that is not already in place, both get the
 * state 5, func_00160410 prepares the sub-sound, and its request is put at
 * the end of the list of the thread that serves it, which is then woken.
 * Returns 0.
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
    char pad_000[0x0C];
    char thread[0x12C];     /* 0x00C */
    Node requests;          /* 0x138 */
    void *lock;             /* 0x144 */
} Worker;

typedef struct {
    char pad_000[0x200];
    Worker *worker;         /* 0x200 */
    Node node;              /* 0x204 */
} Request;

struct Sound {
    char pad_000[0x18];
    int mode;               /* 0x018 */
    int field_1C;
    unsigned int position;  /* 0x020 */
    unsigned int length;    /* 0x024 */
    char pad_028[0x10];
    int flags;              /* 0x038 */
    char pad_03C[0x44];
    Sound **subSounds;      /* 0x080 */
    void *field_84;         /* 0x084 */
    int subSoundCount;      /* 0x088 */
    int subSoundsUsed;      /* 0x08C */
    Sound *parent;          /* 0x090 */
    int subSoundIndex;      /* 0x094 */
    char pad_098[0x70];
    Request *request;       /* 0x108 */
    int openState;          /* 0x10C */
    char pad_110[0x20];
    const Method *table;    /* 0x130 */
    char pad_134[0x14];
    Sound *sample;          /* 0x148 */
    char pad_14C[0x0C];
    unsigned int field_158; /* 0x158 */
};

extern int func_0014A258(void *section);
extern int func_0014A2C0(void *section);
extern int func_00151BE8(Sound *sound, int index, int argument_2);
extern int func_0015CFD0(void *thread, int argument_1);
extern int func_00160410(Sound *sound);

static __inline__ int Sound_IsStream(Sound *sound)
{
    return sound->table[3].fn((char *)sound + sound->table[3].offset);
}

static __inline__ void Node_AddBefore(Node *node, Node *other)
{
    node->prev = other->prev;
    node->next = other;
    other->prev = node;
    node->prev->next = node;
}

int func_0014FEE0(Sound *self, int index, Sound **result)
{
    if (!result) return 37;
    *result = 0;
    if (index < 0) return 37;
    if (index >= self->subSoundCount) return 37;

    *result = self->subSounds[index];

    if (self->subSounds[index] && (self->mode & 0x10000) &&
        Sound_IsStream(self->subSounds[index]) && self->subSounds[index]->openState == 5) {
        return 55;
    }

    if (self->subSounds[index] && self->subSounds[index]->field_84) {
        func_00151BE8(self->subSounds[index], index, 0);
    }

    if (self->subSounds[index] && (self->mode & 0x10000) &&
        Sound_IsStream(self->subSounds[index])) {
        Sound *sound = *result;

        if (index != sound->parent->subSoundIndex ||
            (sound->position != sound->parent->field_158 + sound->sample->length &&
             (sound->length >= sound->sample->length ||
              sound->position != sound->parent->field_158 + sound->length)) ||
            (sound->flags & 0x10)) {
            int error;

            sound->openState = 5;
            self->openState = 5;
            error = func_00160410(sound);
            if (error) return error;

            sound->request->node.data = sound;
            func_0014A258(sound->request->worker->lock);
            Node_AddBefore(&sound->request->node, &sound->request->worker->requests);
            func_0014A2C0(sound->request->worker->lock);
            func_0015CFD0(sound->request->worker->thread, 0);
        }
    }
    return 0;
}
