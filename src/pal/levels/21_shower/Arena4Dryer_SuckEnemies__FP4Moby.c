/* Arena4Dryer_SuckEnemies__FP4Moby -- 696 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Pulls the collected enemies towards the dryer, marks the first one that arrives
 * as sucked in, and emits a cone of dust.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DryerState {
    char pad_00[0x10];
    Moby *enemies[12];              /* 0x10 */
    float heights[12];              /* 0x40 */
    float radii[12];                /* 0x70 */
    float angles[12];               /* 0xA0 */
    unsigned int enemyCount;        /* 0xD0 */
    unsigned int suckedCount;       /* 0xD4 */
    float emitCount;                /* 0xD8 */
} DryerState;

typedef struct DUST_ConeEmitter {
    MATRIX3 matrix;                 /* 0x00 */
    VEC3 pos;                       /* 0x24 */
    float cosine;                   /* 0x30 */
    float unk_34;                   /* 0x34 */
    float unk_38;                   /* 0x38 */
    const void *config;             /* 0x3C */
    VEC3 unk_40;                    /* 0x40 */
    int unk_4C;                     /* 0x4C */
} DUST_ConeEmitter;

extern int D_L21_0028D210;
extern float D_L21_0028D214;
extern char D_L21_0028D218[];

extern float floorf(float x);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
                                                     float time, float timeStep);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

/* Moves a moby to the point between the target and its position. */
static __inline__ void PullTowards(Moby *moby, const VEC3 *target, float t)
{
    VEC3 *out = &moby->matrix.pos;

    out->x = (moby->matrix.pos.x - target->x) * t + target->x;
    out->y = (moby->matrix.pos.y - target->y) * t + target->y;
    out->z = (moby->matrix.pos.z - target->z) * t + target->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Swap(Moby **a, Moby **b)
{
    Moby *first = *a;

    *a = *b;
    *b = first;
}

/* Emits the whole particles of an accumulated count and keeps the fraction. */
static __inline__ void EmitConeDust(int system, const DUST_ConeEmitter *emitter, float *count, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *count;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)whole, (1.0f - start) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

void Arena4Dryer_SuckEnemies__FP4Moby(Moby *self)
{
    DryerState *state = self->state;
    VEC3 pos;
    VEC3 offset;
    DUST_ConeEmitter emitter;
    float t = self->timer / 33.0f;
    unsigned int i;

    Copy(&pos, &self->matrix.pos);
    for (i = state->suckedCount; i < state->enemyCount; i++) {
        Moby *moby = state->enemies[i];

        PullTowards(moby, &pos, t);
        Subtract(&offset, &pos, &moby->matrix.pos);
        if (LengthSquared(&offset) < 1.0f) {
            Swap(&state->enemies[i], &state->enemies[state->suckedCount]);
            state->suckedCount++;
            break;
        }
    }

    Copy(&emitter.pos, &pos);
    emitter.cosine = 0.98f;
    emitter.config = D_L21_0028D218;
    emitter.unk_34 = 23.0f;
    emitter.unk_38 = 23.0f;
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&emitter.matrix, &self->matrix);
    emitter.unk_4C = 0;
    Negate(&emitter.unk_40, &self->matrix.up);
    EmitConeDust(D_L21_0028D210, &emitter, &state->emitCount, D_L21_0028D214);
}
