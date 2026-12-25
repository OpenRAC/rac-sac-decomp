/* HighStakesCard_DrawPop__FP4Moby -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts dust from the place of a card, sized with the card's scale.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct DustConfig {
    float size[4];                          /* 0x00 */
    char pad_10[8];
    float speed[2];                         /* 0x18 */
    char pad_20[0x18];
} DustConfig;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                               /* 0x00 */
    float field_0C;                         /* 0x0C */
    float field_10;                         /* 0x10 */
    float field_14;                         /* 0x14 */
    float field_18;                         /* 0x18 */
    const DustConfig *config;               /* 0x1C */
} DUST_SphereEmitter;

typedef struct HighStakesCardState {
    float scan;                             /* 0x00 */
    unsigned char fanActive;                /* 0x04 */
    char pad_05[7];
    VEC3 projector;                         /* 0x0C */
    struct Moby *other;                     /* 0x18 */
    float emitCount;                        /* 0x1C */
} HighStakesCardState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    HighStakesCardState *state;             /* 0x58 */
} Moby;

extern const DustConfig D_L15_00298460;
extern int D_L15_00259808;
extern float sqrtf(float x);
extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int kind, const DUST_SphereEmitter *emitter, int count, float start, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void ScaleDust(DustConfig *config, float scale)
{
    config->size[3] *= scale;
    config->size[2] *= scale;
    config->size[1] *= scale;
    config->size[0] *= scale;
    config->speed[1] *= scale;
    config->speed[0] *= scale;
}

/* Emits the whole particles that are due and keeps the fraction for the next frame. */
static __inline__ void EmitDust(int kind, const DUST_SphereEmitter *emitter, float *carry, float amount)
{
    float step = amount != 0.0f ? 1.0f / amount : 0.0f;
    float before = *carry;
    float total = before + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(kind, emitter, (int)whole, (1.0f - before) * step, step);
        *carry = total - whole;
    } else {
        *carry = total;
    }
}

void HighStakesCard_DrawPop__FP4Moby(Moby *self)
{
    HighStakesCardState *state = self->state;
    DUST_SphereEmitter emitter;
    DustConfig config;
    float size;

    Copy(&emitter.pos, (const VEC3 *)&self->pos);
    emitter.field_0C = 0.0f;
    emitter.field_10 = 0.05f;
    emitter.field_14 = -1.0f;
    emitter.field_18 = 1.0f;
    size = Length((const VEC3 *)&self->forward);
    config = D_L15_00298460;
    ScaleDust(&config, size);
    emitter.config = &config;
    EmitDust(D_L15_00259808, &emitter, &state->emitCount, 50.0f);
}
