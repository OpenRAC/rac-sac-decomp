/* ExplosiveTank_UpdateExplosionFlame__FP4Moby -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the two fires that burn in a ring around the exploded tank, each at a steady
 * rate per frame, and draws the splotch below it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GENPAR_FireConfig {
    char pad_00[0x40];
} GENPAR_FireConfig;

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

typedef struct TankState {
    char pad_00[0x18];
    float fireCount1;               /* 0x18: fractions of a particle left over */
    float fireCount2;               /* 0x1C */
} TankState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    TankState *state;               /* 0x58 */
} Moby;

extern const VEC3 D_L22_002BA6E0;
extern const VEC3 D_L22_002BA6F0;
extern GENPAR_FireConfig D_L22_0027C320;
extern GENPAR_FireConfig D_L22_0027C360;
extern int D_L22_003C3E70;
extern int D_L22_003C3E74;
extern float floorf(float x);
extern void GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(int system, const GENPAR_FireConfig *config, const GENPAR_CircleXZUniformVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);
extern void ExplosiveTank_DrawSplotch__FP4Moby(Moby *self);

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Emits rate particles per frame, spread evenly over the frame. */
static __inline__ void EmitFire(int system, const FireEmitter *emitter, float *accumulator, float rate)
{
    float before = *accumulator;
    float total = before + rate;
    float step = 1.0f / rate;
    float none = 0.0f;              /* no whole particle is due */
    float whole = floorf(total);

    if (whole > none) {
        GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - before) * step, step);
        *accumulator = total - whole;
    } else {
        *accumulator = total;
    }
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void ExplosiveTank_UpdateExplosionFlame__FP4Moby(Moby *self)
{
    TankState *state = self->state;
    FireEmitter fire1;
    FireEmitter fire2;
    GENPAR_CircleXZUniformVolume volume1;
    GENPAR_CircleXZUniformVolume volume2;
    VEC3 offset;

    SetVec3(&offset, 0.0f, 0.2f, 0.0f);
    AddVec3(&volume1.center, &self->pos, &offset);
    volume1.minRadiusSquared = 2.0f;
    volume1.maxRadiusSquared = 2.5f;
    volume2.center.x = volume1.center.x;
    volume2.center.y = volume1.center.y;
    volume2.center.z = volume1.center.z;
    volume2.minRadiusSquared = 2.0f;
    volume2.maxRadiusSquared = 2.5f;
    fire1.velocity = &D_L22_002BA6E0;
    fire2.velocity = &D_L22_002BA6F0;
    fire1.volume = &volume1;
    fire2.volume = &volume2;
    fire1.config = &D_L22_0027C320;
    fire2.config = &D_L22_0027C360;
    volume1.radiusScale = (2.5f - 2.0f) * (1.0f / 2147483648.0f);
    volume2.radiusScale = (2.5f - 2.0f) * (1.0f / 2147483648.0f);
    EmitFire(D_L22_003C3E70, &fire1, &state->fireCount1, 0.7f);
    EmitFire(D_L22_003C3E74, &fire2, &state->fireCount2, 1.5f);
    ExplosiveTank_DrawSplotch__FP4Moby(self);
}
