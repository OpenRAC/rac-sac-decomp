/* ArenaSteamyAcid_DoPourStart__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one steam particle where the pouring acid starts, in the colour of the acid.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SteamyAcidState {
    int pourTime;                   /* 0x00 */
    int lifeTime;                   /* 0x04 */
    int splashTime;                 /* 0x08 */
    int delay;                      /* 0x0C */
    VEC3 pos;                       /* 0x10 */
    float scroll[3];                /* 0x1C */
    int unk_28;                     /* 0x28 */
    int unk_2C;                     /* 0x2C */
    int colorConfig;                /* 0x30 */
    float unk_34;                   /* 0x34 */
    unsigned int sound;             /* 0x38 */
} SteamyAcidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x7];
    unsigned char color;            /* 0x47 */
    char pad_48[0x10];
    SteamyAcidState *state;         /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float lifeTime;                 /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct STREAK_Config {
    char pad_00[0x2C];
} STREAK_Config;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0, radius1;         /* 0x0C */
    const STREAK_Config *config;    /* 0x14 */
} STREAK_SphereEmitter;

extern const STREAK_Config D_L09_003D5CA0[];
extern int D_L09_002933AC;

extern void *memset(void *dst, int value, unsigned int size);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter, int count, float age, float step);

static __inline__ STREAK_SphereEmitter MakeEmitter(const SteamyAcidState *state)
{
    STREAK_SphereEmitter emitter;

    memset(&emitter, 0, sizeof(emitter));
    emitter.center = state->pos;
    emitter.config = &D_L09_003D5CA0[state->colorConfig];
    return emitter;
}

void ArenaSteamyAcid_DoPourStart__FP4Moby(Moby *self)
{
    STREAK_SphereEmitter emitter = MakeEmitter(self->state);

    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L09_002933AC, &emitter, 1, 0.0f, 0.0f);
}
