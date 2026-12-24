/* TangleVineBlossom_EffectIdle__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the idle smoke of the blossom once the gadget has reached its third level.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct MoverMoby {
    char pad_00[0x70];
} MoverMoby;

typedef struct BlossomState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 velocity;                  /* 0x18 */
    VEC3 carriedVelocity;           /* 0x24 */
    float scale;                    /* 0x30 */
    float scaleSpeed;               /* 0x34 */
    int unk_38;                     /* 0x38 */
    int unk_3C;                     /* 0x3C */
    struct AudioEvent *audio;       /* 0x40 */
    MoverMoby mover;                /* 0x44 */
    float wiltEmission;             /* 0xB4 */
    float idleEmission;             /* 0xB8 */
} BlossomState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct BlossomState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct PAR_SystemIdOrGroup {
    int system;                     /* 0x00 */
    int group;                      /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct SmokeConeEmitter {
    const Moby *moby;               /* 0x00 */
} SmokeConeEmitter;

extern int D_L01_0026CA88;
extern SmokeConeEmitter D_L01_0026CAA0;
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern float floorf(float x);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(
    PAR_SystemIdOrGroup *target, const SmokeConeEmitter *emitter, int count, float start, float step);

/* Emits a number of particles per update and keeps the fraction left over for the next one. */
static __inline__ void EmitContinuous(int system, const SmokeConeEmitter *emitter, float *emission,
                                      float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *emission;
    float total = before + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(
            &target, emitter, (int)count, (1.0f - before) * step, step);
        *emission = total - count;
    } else {
        *emission = total;
    }
}

void TangleVineBlossom_EffectIdle__FP4Moby(Moby *self)
{
    GadgetData *gadget = GADGET_GetData__FUi(13);

    if (gadget->level != 0 && gadget->level != 1) {
        BlossomState *state = self->state;

        D_L01_0026CAA0.moby = self;
        EmitContinuous(D_L01_0026CA88, &D_L01_0026CAA0, &state->idleEmission, 3.0f);
    }
}
