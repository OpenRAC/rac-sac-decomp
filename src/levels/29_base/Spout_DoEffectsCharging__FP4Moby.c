/* Spout_DoEffectsCharging__FP4Moby -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the dust of a charging spout, carrying the fraction of a particle over to
 * the next frame.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SpoutState {
    float dustFraction;             /* 0x00 */
} SpoutState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    SpoutState *state;              /* 0x58 */
} Moby;

typedef struct DUST_SphereEmitter {
    VEC3 position;                  /* 0x00 */
    float innerRadius;              /* 0x0C */
    float outerRadius;              /* 0x10 */
    float unk_14;                   /* 0x14 */
    float scale;                    /* 0x18 */
    const void *config;             /* 0x1C */
} DUST_SphereEmitter;

extern char D_L29_002C1F40[];
extern int D_L29_0027F704;
extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system,
                                                       const DUST_SphereEmitter *emitter,
                                                       int count, float age, float step);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Emits the whole particles due this frame and keeps the rest in *fraction. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float rate,
                                float *fraction)
{
    if (rate > 0.0f) {
        float period = 1.0f / rate;
        float before = *fraction;
        float total = before + rate;
        float count = floorf(total);

        if (count > 0.0f) {
            EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count,
                                                       (1.0f - before) * period, period);
            *fraction = total - count;
        } else {
            *fraction = total;
        }
    }
}

void Spout_DoEffectsCharging__FP4Moby(Moby *self)
{
    SpoutState *state = self->state;
    VEC3 position;
    DUST_SphereEmitter emitter;

    CopyVector(&position, &self->position);
    CopyVector(&emitter.position, &position);
    emitter.innerRadius = 0.0f;
    emitter.outerRadius = 1.75f;
    emitter.unk_14 = 0.7f;
    emitter.scale = 1.0f;
    emitter.config = D_L29_002C1F40;
    EmitDust(D_L29_0027F704, &emitter, 0.8f, &state->dustFraction);
}
