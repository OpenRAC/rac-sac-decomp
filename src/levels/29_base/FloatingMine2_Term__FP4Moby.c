/* FloatingMine2_Term__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the effects attached to the mine and its flashlight.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct EffectCallback EffectCallback;

typedef struct EffectMethod {
    short offset;                   /* 0x00 */
    short pad_02;
    int (*call)(void *self, struct Moby *owner);    /* 0x04 */
} EffectMethod;

typedef struct EffectRemoveMethod {
    short offset;                   /* 0x00 */
    short pad_02;
    void (*call)(void *self, struct Moby *owner);   /* 0x04 */
} EffectRemoveMethod;

typedef struct EffectVtable {
    EffectMethod unk_00[2];         /* 0x00 */
    EffectRemoveMethod remove;      /* 0x10 */
    EffectMethod unk_18;            /* 0x18 */
    EffectMethod end;               /* 0x20 */
} EffectVtable;

/* An effect attached to the moby, removed with it. */
struct EffectCallback {
    char pad_00[8];
    const EffectVtable *vtable;     /* 0x08 */
};

typedef struct EffectCallbackManager {
    EffectCallback *head;           /* 0x00 */
} EffectCallbackManager;

typedef struct Flashlight Flashlight;

typedef struct FloatingMine2State {
    Flashlight *flashlight;         /* 0x00 */
    unsigned char hasFlashlight;    /* 0x04 */
    VEC3 lightPos;                  /* 0x08 */
    float damping;                  /* 0x14 */
    EffectCallbackManager effects;  /* 0x18 */
    float bobSpeed;                 /* 0x1C */
    float baseHeight;               /* 0x20 */
    float bobOffset;                /* 0x24 */
    unsigned int sound;             /* 0x28 */
} FloatingMine2State;

typedef struct FloatingMine2Params {
    void *trigger;                  /* 0x00 */
    char pad_04[4];
    struct Moby *leak;              /* 0x08 */
} FloatingMine2Params;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    FloatingMine2Params *params;    /* 0x54 */
    FloatingMine2State *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

extern void Flashlight_Destroy__FP10Flashlight(Flashlight *light);

static __inline__ void ReleaseEffects(EffectCallbackManager *manager, struct Moby *moby)
{
    while (manager->head != 0) {
        EffectCallback *effect = manager->head;

        effect->vtable->end.call((char *)effect + effect->vtable->end.offset, moby);
        effect->vtable->remove.call((char *)effect + effect->vtable->remove.offset, moby);
    }
}

void FloatingMine2_Term__FP4Moby(Moby *self)
{
    FloatingMine2State *state = self->state;

    ReleaseEffects(&state->effects, self);
    if (state->hasFlashlight)
        Flashlight_Destroy__FP10Flashlight(state->flashlight);
}
