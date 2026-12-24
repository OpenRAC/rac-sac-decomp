/* Arena4Shower_DoEffectsOff__FP4Moby -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a few particles at a random rate from the nozzle of a shower that is
 * off, and tints the shower green.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ShowerState {
    char pad_00[0x4C];
    float emitCount;                        /* 0x4C */
} ShowerState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    ShowerState *state;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
} Moby;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                               /* 0x00 */
    float field_0C;                         /* 0x0C */
    float field_10;                         /* 0x10 */
    float field_14;                         /* 0x14 */
    float field_18;                         /* 0x18 */
    const void *config;                     /* 0x1C */
} DUST_SphereEmitter;

extern int D_L21_0028D280;
extern const char D_L21_002CC458[];
extern float floorf(float x);
extern int rand(void);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float age, float step);

static __inline__ void CopyVec(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.65661287e-10f * range + low;
}

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitAtRate(int system, const DUST_SphereEmitter *emitter, float *carry, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *carry;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

void Arena4Shower_DoEffectsOff__FP4Moby(Moby *self)
{
    ShowerState *state = self->state;
    VEC3 pos;
    DUST_SphereEmitter emitter;

    CopyVec(&pos, &self->pos);
    AddScaled(&pos, &self->up, -3.65f);
    AddScaled(&pos, &self->forward, 3.496f);
    emitter.pos.x = pos.x;
    emitter.pos.y = pos.y;
    emitter.pos.z = pos.z;
    emitter.field_0C = 0.0f;
    emitter.field_10 = 0.5f;
    emitter.field_14 = -1.0f;
    emitter.field_18 = 1.0f;
    emitter.config = D_L21_002CC458;
    EmitAtRate(D_L21_0028D280, &emitter, &state->emitCount, RandomRange(0.025f, 0.1f));
    self->color = 0xFF00FF00;
    self->flags |= 0x40;
}
