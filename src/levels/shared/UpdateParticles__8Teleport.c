/* UpdateParticles__8Teleport -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the teleport's particles from a small circle at the moby's position, two
 * per update, and keeps the fraction that is left for the next one.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct Teleport {
    char pad_00[0x10];
    float phase;                            /* 0x10 */
    float emitted;                          /* 0x14 */
    float phaseRate;                        /* 0x18 */
    int framesLeft;                         /* 0x1C */
    Moby *moby;                             /* 0x20 */
} Teleport;

typedef struct GENPAR_CircleXZVolume {
    VEC3 center;                            /* 0x00 */
    float minRadius;                        /* 0x0C */
    float maxRadius;                        /* 0x10 */
    float radiusScale;                      /* 0x14 */
} GENPAR_CircleXZVolume;

struct GENPAR_UVColorVelConfig;

extern struct GENPAR_UVColorVelConfig D_L01_0026D000;
extern const VEC3 D_L01_002AEC68;
extern int g_teleparticleID;
extern float floorf(float x);
extern void GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC21GENPAR_CircleXZVolumePC4VEC3iff(int system, const struct GENPAR_UVColorVelConfig *config, const GENPAR_CircleXZVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* What the particles of one emitter are made from. */
typedef struct Emitter {
    const struct GENPAR_UVColorVelConfig *config;
    const GENPAR_CircleXZVolume *volume;
    const VEC3 *velocity;
} Emitter;

/* Emits rate particles per update, if more than minimum are due, and keeps the fraction left over. */
static __inline__ void EmitAtRate(int system, const Emitter *emitter, float *emitted, float rate, float minimum)
{
    float start = *emitted;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > minimum) {
        GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC21GENPAR_CircleXZVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - start) * (1.0f / rate), 1.0f / rate);
        *emitted = total - whole;
    } else {
        *emitted = total;
    }
}

void UpdateParticles__8Teleport(Teleport *self)
{
    Emitter emitter;
    GENPAR_CircleXZVolume volume;

    CopyVec3(&volume.center, &self->moby->pos);
    emitter.velocity = &D_L01_002AEC68;
    emitter.volume = &volume;
    emitter.config = &D_L01_0026D000;
    volume.minRadius = 0.0f;
    volume.maxRadius = 0.5f;
    volume.radiusScale = (0.5f - 0.0f) * (1.0f / 2147483648.0f);
    EmitAtRate(g_teleparticleID, &emitter, &self->emitted, 2.0f, 0.0f);
}
