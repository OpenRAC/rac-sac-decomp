/* GasTrapController_DrawEmission__FP4Moby -- 1724 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the gas of the trap at its one or two outlets: at each a stream of
 * smoke and a stream of highlights, from a point that is shaken a little.
 *
 * The retail code draws one random number that it does not use, and takes
 * another one modulo 10 without using the remainder. The fourth components
 * of the outlet positions and of the shaken points are copied and never read.
 * The second outlet uses the smoke system for its highlights too.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct GasTrapParams {
    char pad_00[0x28];
    Moby *outlet;               /* 0x28 */
    Moby *secondOutlet;         /* 0x2C */
} GasTrapParams;

typedef struct GasTrapState {
    float smokeTime;            /* 0x00 */
    float highlightTime;        /* 0x04 */
    float secondSmokeTime;      /* 0x08 */
    float secondHighlightTime;  /* 0x0C */
} GasTrapState;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    GasTrapParams *params;      /* 0x54 */
    GasTrapState *state;        /* 0x58 */
};

typedef struct DUST_Config DUST_Config;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
    float radius;               /* 0x0C */
    float unk_10;               /* 0x10 */
    float unk_14;               /* 0x14 */
    float unk_18;               /* 0x18 */
    const DUST_Config *config;  /* 0x1C */
} DUST_SphereEmitter;

typedef struct ParticleSystem {
    int id;                     /* 0x00 */
} ParticleSystem;

extern const DUST_Config D_L29_002C0788;
extern const DUST_Config D_L29_002C07C0;
extern ParticleSystem D_L29_0027E828;
extern ParticleSystem g_AcidSmoke_SmokeHighlightEmitter;

extern int rand(void);
extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

static __inline__ float RandomFloat(float range)
{
    return (float)rand() * 4.656613e-10f * range;
}

static __inline__ float RandomRange(float low, float high)
{
    return RandomFloat(high - low) + low;
}

static __inline__ int RandomInt(int range)
{
    return rand() % range;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* Emits the particles that are due after a step of time. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *start, float step)
{
    float rate = step != 0.0f ? 1.0f / step : 0.0f;
    float old = *start;
    float time = old + step;
    float count = floorf(time);

    if (count > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - old) * rate, rate);
        *start = time - count;
    } else {
        *start = time;
    }
}

void GasTrapController_DrawEmission__FP4Moby(Moby *self)
{
    GasTrapParams *params = self->params;
    GasTrapState *state = self->state;
    DUST_SphereEmitter emitter;
    float scale = 1.0f;

    rand();
    emitter.unk_18 = scale;
    emitter.unk_14 = 0.6f;
    {
        VEC4 pos = params->outlet->pos;

        emitter.radius = 0.08f;
        emitter.unk_10 = 0.1f;
        RandomInt(10);
        {
            VEC4 smoke = {
                pos.x + RandomRange(-0.05f, 0.05f),
                pos.y + RandomRange(-0.05f, 0.05f),
                pos.z + RandomRange(-0.05f, 0.05f)
            };

            emitter.config = &D_L29_002C0788;
            Copy(&emitter.pos, &smoke);
            EmitDust(D_L29_0027E828.id, &emitter, &state->smokeTime, 0.47f);
            {
                VEC4 highlight = {
                    pos.x + RandomRange(-0.05f, 0.05f),
                    pos.y + RandomRange(-0.05f, 0.05f),
                    pos.z + RandomRange(-0.05f, 0.05f)
                };

                emitter.config = &D_L29_002C07C0;
                Copy(&emitter.pos, &highlight);
                EmitDust(g_AcidSmoke_SmokeHighlightEmitter.id, &emitter, &state->highlightTime, 0.95f);
                if (params->secondOutlet != 0) {
                    VEC4 secondPos = params->secondOutlet->pos;
                    VEC4 secondSmoke = {
                        secondPos.x + RandomRange(-0.05f, 0.05f),
                        secondPos.y + RandomRange(-0.05f, 0.05f),
                        secondPos.z + RandomRange(-0.05f, 0.05f)
                    };

                    emitter.config = &D_L29_002C0788;
                    Copy(&emitter.pos, &secondSmoke);
                    EmitDust(D_L29_0027E828.id, &emitter, &state->secondSmokeTime, 0.47f);
                    {
                        VEC4 secondHighlight = {
                            secondPos.x + RandomRange(-0.05f, 0.05f),
                            secondPos.y + RandomRange(-0.05f, 0.05f),
                            secondPos.z + RandomRange(-0.05f, 0.05f)
                        };

                        emitter.config = &D_L29_002C07C0;
                        Copy(&emitter.pos, &secondHighlight);
                        EmitDust(D_L29_0027E828.id, &emitter, &state->secondHighlightTime, 0.95f);
                    }
                }
            }
        }
    }
}
