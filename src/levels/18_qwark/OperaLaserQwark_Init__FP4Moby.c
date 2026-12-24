/* OperaLaserQwark_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the laser Qwark, constructs its state with the laser eyes effect and
 * resets it. Returns 1. The state is tested for null only around the construction,
 * and the table of the base effect is stored and then replaced by that of the eyes.
 */

/* Base of the effects a moby draws with itself. */
typedef struct EffectCallback {
    struct EffectCallback *previous;    /* 0x00 */
    struct EffectCallback *next;        /* 0x04 */
    const void *vtable;                 /* 0x08 */
} EffectCallback;

typedef struct QwarkLaserEyes {
    EffectCallback base;            /* 0x000 */
    char pad_0C[0x140];
} QwarkLaserEyes;

typedef struct OperaLaserQwarkState {
    float energy;                   /* 0x000 */
    QwarkLaserEyes eyes;            /* 0x004 */
    int sound;                      /* 0x150 */
    unsigned char stopped;          /* 0x154 */
} OperaLaserQwarkState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    OperaLaserQwarkState *state;    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *D_L18_00214250;
extern const char _vt$14EffectCallback[];
extern const char _vt$14QwarkLaserEyes[];
typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;

static __inline__ EffectCallback *ConstructEffect(EffectCallback *self)
{
    self->vtable = _vt$14EffectCallback;
    self->previous = 0;
    self->next = 0;
    return self;
}

static __inline__ QwarkLaserEyes *ConstructEyes(QwarkLaserEyes *self)
{
    ConstructEffect(&self->base);
    self->base.vtable = _vt$14QwarkLaserEyes;
    return self;
}

static __inline__ OperaLaserQwarkState *ConstructState(OperaLaserQwarkState *self)
{
    if (self != 0)
        ConstructEyes(&self->eyes);
    return self;
}

int OperaLaserQwark_Init__FP4Moby(Moby *self)
{
    OperaLaserQwarkState *state;

    D_L18_00214250 = self;
    state = ConstructState(self->state);
    state->energy = 0.0f;
    self->phase = 0;
    self->timer = 0.0f;
    state->stopped = 0;
    state->sound = G_invalidSoundHandle.id;
    return 1;
}
