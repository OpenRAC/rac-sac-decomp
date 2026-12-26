/* PostAnimCallback__10SoapSplashP4Moby -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits soap foam from a random point between a random bone of the moby and the
 * parent of that bone.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
} Moby;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
    float field_0C;             /* 0x0C */
    float field_10;             /* 0x10 */
    float field_14;             /* 0x14 */
    float field_18;             /* 0x18 */
    const char *config;         /* 0x1C */
} DUST_SphereEmitter;

typedef struct SoapSplashParams {
    int unk_00;
    float rate;                 /* 0x04 */
} SoapSplashParams;

typedef struct SoapSplash {
    char pad_00[0xC];
    const SoapSplashParams *params; /* 0x0C */
    float emission;             /* 0x10 */
} SoapSplash;

extern const char D_L21_002D02B8[];     /* foam configuration */
extern int D_L21_0028FB68;              /* foam particle system */

extern int rand(void);
extern float floorf(float x);
extern unsigned int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern const MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

static __inline__ float RandomFloat(float min, float max)
{
    float range = max - min;

    return min + (float)rand() * 4.656612873e-10f * range;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(VEC4 *out, const VEC4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitAtRate(int system, const DUST_SphereEmitter *emitter, float *emission, float rate)
{
    float before;
    float step;
    float total;
    float count;

    if (rate != 0.0f) {
        step = 1.0f / rate;
    } else {
        step = 0.0f;
    }
    before = *emission;
    total = before + rate;
    count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - before) * step, step);
        *emission = total - count;
    } else {
        *emission = total;
    }
}

void PostAnimCallback__10SoapSplashP4Moby(SoapSplash *self, Moby *moby)
{
    VEC4 pos;
    DUST_SphereEmitter emitter;
    int bone = RandomBelow(ANIM_GetBoneCount__FPC4Moby(moby));
    const MATRIX4 *matrix = ANIM_GetBoneMatrix__FPC4MobyUib(moby, bone, 0);
    const MATRIX4 *parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, bone, 0);

    pos.w = 1.0f;
    Subtract(&pos, &matrix->row[3], &parent->row[3]);
    Scale(&pos, RandomFloat(0.01f, 1.0f));
    Add(&pos, &parent->row[3]);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, &moby->matrix, &pos);

    CopyVec(&emitter.pos, &pos);
    emitter.field_0C = 0.0f;
    emitter.field_14 = -1.0f;
    emitter.field_10 = 0.0f;
    emitter.field_18 = 1.0f;
    emitter.config = D_L21_002D02B8;
    EmitAtRate(D_L21_0028FB68, &emitter, &self->emission, self->params->rate);
}
