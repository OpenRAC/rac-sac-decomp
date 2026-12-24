/* PostAnimCallback__8TimeWarpP4Moby -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flickers the colour of the warped moby and emits two kinds of dust from a
 * random point along one of its bones. The random blend of the colour starts at
 * zero, and that zero is still added to it.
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
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x24];
    unsigned int flags;             /* 0x64 */
    unsigned int blendColor;        /* 0x68 */
} Moby;

typedef struct TimeWarpConfig {
    int frames;                     /* 0x00 */
} TimeWarpConfig;

typedef struct TimeWarp {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const struct TimeWarpVtbl *vtbl;    /* 0x08 */
    const TimeWarpConfig *config;   /* 0x0C */
    float dust;                     /* 0x10 */
    float field_14;                 /* 0x14 */
    int frames;                     /* 0x18 */
    struct Moby *moby;              /* 0x1C */
} TimeWarp;

typedef struct DUST_Config DUST_Config;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
    float innerRadius;              /* 0x0C */
    float outerRadius;              /* 0x10 */
    float field_14;                 /* 0x14 */
    float scale;                    /* 0x18 */
    const DUST_Config *config;      /* 0x1C */
} DUST_SphereEmitter;

extern unsigned int D_L03_002976F4;
extern unsigned int D_L03_002976F8;
extern float D_L03_002976EC;
extern float D_L03_002976F0;
extern int D_L03_002976E4;
extern int D_L03_002976E8;
extern const DUST_Config D_L03_002D8F18;
extern const DUST_Config D_L03_002D8F50;

extern int rand(void);
extern float floorf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int world);
extern MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int world);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count,
    float age, float step);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *pending, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *pending;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - before) * step, step);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

void PostAnimCallback__8TimeWarpP4Moby(TimeWarp *self, Moby *moby)
{
    VEC4 pos;
    DUST_SphereEmitter emitter;
    int bone;
    const MATRIX4 *matrix;
    const MATRIX4 *parent;
    float along;

    moby->blendColor = COLOR_Lerp__FUiUif(D_L03_002976F4, D_L03_002976F8, RandomFloat(0.0f, 1.0f));
    bone = RandomIndex(ANIM_GetBoneCount__FPC4Moby(moby));
    matrix = ANIM_GetBoneMatrix__FPC4MobyUib(moby, bone, 0);
    parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, bone, 0);

    pos.w = 1.0f;
    Subtract(&pos, &matrix->row[3], &parent->row[3]);
    along = RandomFloat(0.01f, 1.0f);
    Scale(&pos, &pos, along);
    Add(&pos, &pos, &parent->row[3]);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, &moby->matrix, &pos);

    emitter.pos.x = pos.x;
    emitter.pos.y = pos.y;
    emitter.pos.z = pos.z;
    emitter.innerRadius = D_L03_002976EC;
    emitter.outerRadius = D_L03_002976F0;
    emitter.field_14 = 0.0f;
    emitter.scale = 1.0f;
    emitter.config = &D_L03_002D8F18;
    EmitDust(D_L03_002976E4, &emitter, &self->dust, 1.0f / 8.0f);
    emitter.config = &D_L03_002D8F50;
    EmitDust(D_L03_002976E8, &emitter, &self->field_14, 1.0f / 4.0f);
}
