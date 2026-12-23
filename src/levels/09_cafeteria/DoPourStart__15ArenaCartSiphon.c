/* DoPourStart__15ArenaCartSiphon -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one streak particle, in the colour of the liquid, where the pouring starts.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct STREAK_Config {
    char pad_00[0x2C];
} STREAK_Config;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float unk_0C;
    float unk_10;
    const STREAK_Config *config;    /* 0x14 */
} STREAK_SphereEmitter;

typedef struct SiphonConfig {
    int color;                      /* 0x00 */
} SiphonConfig;

typedef struct ArenaCartSiphon {
    char pad_00[0xC];
    const SiphonConfig *config;     /* 0x0C */
    char pad_10[0x40];
    VEC3 pourPos;                   /* 0x50 */
} ArenaCartSiphon;

extern const STREAK_Config D_L09_003D8DC8[];
extern int D_L09_00294F28;

extern void *memset(void *dst, int value, unsigned int size);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter, int count, float a, float b);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ STREAK_SphereEmitter MakeEmitter(const ArenaCartSiphon *siphon)
{
    STREAK_SphereEmitter emitter;

    memset(&emitter, 0, sizeof(emitter));
    Set(&emitter.center, siphon->pourPos.x, siphon->pourPos.y, siphon->pourPos.z);
    emitter.config = &D_L09_003D8DC8[siphon->config->color];
    return emitter;
}

void DoPourStart__15ArenaCartSiphon(ArenaCartSiphon *self)
{
    STREAK_SphereEmitter emitter = MakeEmitter(self);

    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L09_00294F28, &emitter, 1, 0.0f, 0.0f);
}
