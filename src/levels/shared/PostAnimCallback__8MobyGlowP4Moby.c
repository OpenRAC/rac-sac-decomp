/* PostAnimCallback__8MobyGlowP4Moby -- 1376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow cards of a moby at random points along its bones; fewer and
 * bigger ones the farther the camera is. A random number of the range at 0x10
 * of the parameters is drawn for each card and never used, and the w of the first
 * three matrix rows is set to zero twice, as in the retail code.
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

typedef int Quad __attribute__((mode(TI)));

/* A matrix copied one row at a time. */
typedef union AMtx {
    Quad quad[4];
    VEC4 row[4];
} AMtx;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    VEC3 scale;                     /* 0x90 */
} ApeObj;

typedef struct Moby {
    VEC4 row[4];                    /* 0x00 */
    char pad_40[0xC];
    ApeObj *object;                 /* 0x4C */
} Moby;

typedef struct MobyGlowParams {
    unsigned int count;             /* 0x00 */
    float sizeMin;                  /* 0x04 */
    float sizeMax;                  /* 0x08 */
    unsigned int color;             /* 0x0C */
    unsigned int rangeMin;          /* 0x10 */
    unsigned int rangeMax;          /* 0x14 */
    char pad_18[8];
    const unsigned int *excluded;   /* 0x20 */
    unsigned int excludedCount;     /* 0x24 */
} MobyGlowParams;

typedef struct MobyGlow {
    char pad_00[0xC];
    const MobyGlowParams *params;   /* 0x0C */
    const unsigned char *bones;     /* 0x10 */
    unsigned int material;          /* 0x14 */
} MobyGlow;

extern MATRIX4 g_cam_worldMat;

extern int rand(void);
extern float sqrtf(float x);
extern float MU_EstCubeRootPositive__Ff(float x);
extern int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern const MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern void PreScale__4AMtxRC5AVec3(AMtx *self, const VEC3 *scale);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
struct DrawObj;
extern struct DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Distance(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return Sqrt(dx * dx + dy * dy + dz * dz);
}

static __inline__ const VEC4 *Position(const MATRIX4 *m)
{
    return &m->row[3];
}

static __inline__ float LengthSquared(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

/* rand() goes up to 2^31. */
#define RAND_SCALE (1.0f / 2147483648.0f)

static __inline__ float ScaledRandom(float scale)
{
    return rand() * scale;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ScaledRandom(RAND_SCALE);
}

static __inline__ unsigned int RandomBelow(unsigned int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ unsigned int RandomInt(unsigned int low, unsigned int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ void Sub(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add(VEC3 *v, const VEC4 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static __inline__ void GetMatrix(const ApeObj *object, AMtx *out)
{
    out->quad[0] = object->matrix.quad[0];
    out->quad[1] = object->matrix.quad[1];
    out->quad[2] = object->matrix.quad[2];
    out->quad[3] = object->matrix.quad[3];
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

static __inline__ VEC4 *Row(MATRIX4 *m, int i)
{
    return &m->row[i];
}

static __inline__ const VEC4 *SourceRow(const AMtx *m, int i)
{
    return &m->row[i];
}

static __inline__ void ToMatrix4(MATRIX4 *out, const AMtx *in)
{
    CopyRow(&out->row[0], SourceRow(in, 0));
    CopyRow(Row(out, 1), SourceRow(in, 1));
    CopyRow(Row(out, 2), SourceRow(in, 2));
    CopyRow(Row(out, 3), SourceRow(in, 3));
    out->row[0].w = 0.0f;
    out->row[1].w = 0.0f;
    out->row[2].w = 0.0f;
    out->row[3].w = 1.0f;
}

void PostAnimCallback__8MobyGlowP4Moby(MobyGlow *self, Moby *moby)
{
    float distance = Distance(Position(&g_cam_worldMat), &moby->row[3]);
    const MobyGlowParams *params = self->params;
    unsigned int boneCount = ANIM_GetBoneCount__FPC4Moby(moby);
    const unsigned int *excluded = params->excluded;
    unsigned int excludedCount = params->excludedCount;
    float nearest = 30.0f;
    float farthest;
    float fade = (distance - 8.0f) * 1.8f;
    float growth;
    unsigned int i;

    fade = *Max(&nearest, &fade);
    farthest = 90.0f;
    fade = *Min(&fade, &farthest);
    if (fade > 31.0f)
        growth = MU_EstCubeRootPositive__Ff(fade - 30.0f);
    else
        growth = 1.0f;
    fade *= 0.01f;
    for (i = 0; i < params->count; i++) {
        VEC3 pos;
        AMtx scaled;
        MATRIX4 matrix;
        const MATRIX4 *bone;
        const MATRIX4 *parent;
        unsigned int index, j;
        float scale, size;

        if (ScaledRandom(RAND_SCALE) < fade)
            continue;
        index = i % boneCount;
        if (self->bones != 0 && self->bones[index] == 0)
            continue;
        for (j = 0; j < excludedCount; j++) {
            if (excluded[j] == index)
                goto next_card;
        }
        bone = ANIM_GetBoneMatrix__FPC4MobyUib(moby, index, 0);
        parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, index, 0);
        Sub(&pos, &bone->row[3], &parent->row[3]);
        Scale(&pos, ScaledRandom(RAND_SCALE));
        Add(&pos, &parent->row[3]);
        GetMatrix(moby->object, &scaled);
        PreScale__4AMtxRC5AVec3(&scaled, &moby->object->scale);
        ToMatrix4(&matrix, &scaled);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &matrix, &pos);
        scale = Sqrt(LengthSquared(&moby->row[2]) * LengthSquared(&bone->row[2]));
        RandomInt(params->rangeMin, params->rangeMax);
        size = RandomFloat(params->sizeMin * scale, params->sizeMax * scale) * growth;
        DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, self->material, size, size, params->color, 0, 0.0f);
    next_card:
        ;
    }
}
