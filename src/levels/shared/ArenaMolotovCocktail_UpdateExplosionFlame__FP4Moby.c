/* ArenaMolotovCocktail_UpdateExplosionFlame__FP4Moby -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the two fire layers of a burning molotov cocktail just above the
 * ground, with a larger ring for the large explosion, then draws the burnt
 * splotch underneath.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GENPAR_FireConfig GENPAR_FireConfig;

typedef struct GENPAR_CircleXZUniformVolume {
    VEC3 center;                    /* 0x00 */
    float minRadiusSquared;         /* 0x0C */
    float maxRadiusSquared;         /* 0x10 */
    float radiusScale;              /* 0x14 */
} GENPAR_CircleXZUniformVolume;

typedef struct FireEmitter {
    const GENPAR_FireConfig *config;                /* 0x00 */
    const GENPAR_CircleXZUniformVolume *volume;     /* 0x04 */
    const VEC3 *velocity;                           /* 0x08 */
} FireEmitter;

typedef struct MolotovData {
    char pad_00[0x30];
    float innerEmission;            /* 0x30 */
    float outerEmission;            /* 0x34 */
    char pad_38[0xC];
    unsigned char isLarge;          /* 0x44 */
} MolotovData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    MolotovData *data;              /* 0x58 */
} Moby;

extern const GENPAR_FireConfig D_L03_00294E18;
extern const GENPAR_FireConfig D_L03_00294E58;
extern const GENPAR_FireConfig D_L03_00294E98;
extern const GENPAR_FireConfig D_L03_00294ED8;
extern const VEC3 D_L03_002D5458;
extern const VEC3 D_L03_002D5468;
extern const VEC3 D_L03_002D5478;
extern const VEC3 D_L03_002D5488;
extern int D_L03_003DC7C4;
extern int D_L03_003DC7C8;
extern int D_L03_003DC7CC;
extern int D_L03_003DC7D0;

extern float floorf(float x);
extern void GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(int system, const GENPAR_FireConfig *config, const GENPAR_CircleXZUniformVolume *volume, const VEC3 *velocity, int count, float time, float timeStep);
extern void ArenaMolotovCocktail_DrawSplotch__FP4Moby(Moby *moby);

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void EmitFire(int system, const FireEmitter *emitter, float *emission, float amount)
{
    float timeStep = amount != 0.0f ? 1.0f / amount : 0.0f;
    float previous = *emission;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - previous) * timeStep, timeStep);
        *emission = total - whole;
    } else {
        *emission = total;
    }
}

void ArenaMolotovCocktail_UpdateExplosionFlame__FP4Moby(Moby *self)
{
    MolotovData *data = self->data;
    FireEmitter inner;
    FireEmitter outer;
    GENPAR_CircleXZUniformVolume innerVolume;
    GENPAR_CircleXZUniformVolume outerVolume;
    VEC3 offset;

    SetVec3(&offset, 0.0f, 0.2f, 0.0f);
    AddVec3(&innerVolume.center, &self->pos, &offset);
    CopyVec3(&outerVolume.center, &innerVolume.center);
    if (data->isLarge) {
        innerVolume.minRadiusSquared = 1.5f;
        innerVolume.maxRadiusSquared = 2.5f;
        outerVolume.minRadiusSquared = 1.5f;
        outerVolume.maxRadiusSquared = 2.5f;
        inner.velocity = &D_L03_002D5458;
        outer.velocity = &D_L03_002D5468;
        inner.volume = &innerVolume;
        outer.volume = &outerVolume;
        inner.config = &D_L03_00294E18;
        outer.config = &D_L03_00294E58;
        innerVolume.radiusScale = (2.5f - 1.5f) / 2147483648.0f;
        outerVolume.radiusScale = (2.5f - 1.5f) / 2147483648.0f;
        EmitFire(D_L03_003DC7C4, &inner, &data->innerEmission, 0.4f);
        EmitFire(D_L03_003DC7C8, &outer, &data->outerEmission, 3.0f);
    } else {
        innerVolume.minRadiusSquared = 0.7f;
        innerVolume.maxRadiusSquared = 1.3f;
        outerVolume.minRadiusSquared = 0.7f;
        outerVolume.maxRadiusSquared = 1.3f;
        inner.velocity = &D_L03_002D5478;
        outer.velocity = &D_L03_002D5488;
        inner.volume = &innerVolume;
        outer.volume = &outerVolume;
        inner.config = &D_L03_00294E98;
        outer.config = &D_L03_00294ED8;
        innerVolume.radiusScale = (1.3f - 0.7f) / 2147483648.0f;
        outerVolume.radiusScale = (1.3f - 0.7f) / 2147483648.0f;
        EmitFire(D_L03_003DC7CC, &inner, &data->innerEmission, 0.7f);
        EmitFire(D_L03_003DC7D0, &outer, &data->outerEmission, 3.0f);
    }
    ArenaMolotovCocktail_DrawSplotch__FP4Moby(self);
}
