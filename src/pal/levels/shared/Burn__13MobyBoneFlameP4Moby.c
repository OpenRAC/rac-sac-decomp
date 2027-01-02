/* Burn__13MobyBoneFlameP4Moby -- 1668 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the flame, smoke and sparks of a burning bone: from a random point between
 * the bone and its parent, moved by the offset of the flame, in a direction
 * that is mostly up. The results of two rand() calls are not used, one of them
 * after a remainder by 25. The w of the smoke and spark points is copied but
 * never read.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC3 right;                             /* 0x00 */
    float rightW;
    VEC3 forward;                           /* 0x10 */
    float forwardW;
    VEC3 up;                                /* 0x20 */
    float upW;
    VEC3 pos;                               /* 0x30 */
    float posW;
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct MobyBoneFlame {
    char pad_00[0xC];
    float flameCount;                       /* 0x0C */
    float smokeCount;                       /* 0x10 */
    float sparkCount;                       /* 0x14 */
    unsigned int bone;                      /* 0x18 */
    VEC3 offset;                            /* 0x1C */
} MobyBoneFlame;

typedef struct DUST_Config DUST_Config;

typedef struct DUST_ConeEmitter {
    MATRIX3 axes;                           /* 0x00 */
    VEC3 pos;                               /* 0x24 */
    float minCosine;                        /* 0x30 */
    float minRadius;                        /* 0x34 */
    float maxRadius;                        /* 0x38 */
    const DUST_Config *config;              /* 0x3C */
    VEC3 velocity;                          /* 0x40 */
    int unk_4C;                             /* 0x4C */
} DUST_ConeEmitter;

extern const VEC3 G_UpVector;
extern const DUST_Config D_L07_0029AFE0;
extern const DUST_Config D_L07_0029B018;
extern const DUST_Config D_L07_0029B050;
extern int D_L07_0025C6F8;
extern int D_L07_0025C6FC;
extern int D_L07_0025C700;
extern int rand(void);
extern float floorf(float x);
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int b);
extern const MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int b);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float time, float timeStep);

/* rand() goes up to 2^31. */
static __inline__ float RandomFloat(float max)
{
    return rand() * (1.0f / 2147483648.0f) * max;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ float RandomRange(float min, float max)
{
    return rand() * (1.0f / 2147483648.0f) * (max - min) + min;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void ScaleBy(VEC3 *out, float scale, const VEC3 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *axis, float scale)
{
    out->x += axis->x * scale;
    out->y += axis->y * scale;
    out->z += axis->z * scale;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Adds what one frame emits to the count and emits the whole particles when there are more than the least number. */
static __inline__ void EmitDust(int system, const DUST_ConeEmitter *emitter, float *count)
{
    float least = 0.0f;
    float start = *count;
    float total = start + 1.0f;
    float whole = floorf(total);

    if (whole > least) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)whole, 1.0f - start, 1.0f);
        *count = total - whole;
    } else {
        *count = total;
    }
}

void Burn__13MobyBoneFlameP4Moby(MobyBoneFlame *self, const Moby *moby)
{
    const MATRIX4 *bone = ANIM_GetBoneMatrix__FPC4MobyUib(moby, self->bone, 0);
    const MATRIX4 *parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, self->bone, 0);
    VEC4 pos;
    VEC3 velocity;
    DUST_ConeEmitter emitter;

    pos.w = 1.0f;
    SubVec3((VEC3 *)&pos, &bone->pos, &parent->pos);
    ScaleVec3((VEC3 *)&pos, (VEC3 *)&pos, RandomFloat(0.25f));
    AddVec3((VEC3 *)&pos, &parent->pos);
    AddScaled((VEC3 *)&pos, &bone->up, self->offset.x);
    AddScaled((VEC3 *)&pos, &bone->right, self->offset.y);
    AddScaled((VEC3 *)&pos, &bone->forward, self->offset.z);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, &moby->matrix, &pos);

    ScaleBy(&velocity, RandomRange(0.8f * (1.0f / 25.0f), 1.6f * (1.0f / 25.0f)), &G_UpVector);
    AddScaled(&velocity, &moby->matrix.up, self->offset.x);
    AddScaled(&velocity, &moby->matrix.right, self->offset.y);
    AddScaled(&velocity, &moby->matrix.forward, self->offset.z);
    rand();

    emitter.minCosine = 0.99f;
    CopyVec3(&emitter.pos, (const VEC3 *)&pos);
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&emitter.axes, &moby->matrix);
    emitter.minRadius = 0.0f;
    emitter.maxRadius = 0.02f;
    CopyVec3(&emitter.velocity, &velocity);
    emitter.config = &D_L07_0029AFE0;
    emitter.unk_4C = 0;
    EmitDust(D_L07_0025C6F8, &emitter, &self->flameCount);
    RandomInt(25);
    {
        VEC4 smoke;

        smoke = (VEC4){pos.x + RandomRange(-0.05f, 0.05f), pos.y + RandomRange(-0.05f, 0.05f), pos.z + RandomRange(-0.05f, 0.05f)};

        emitter.config = &D_L07_0029B018;
        emitter.pos.x = smoke.x;
        emitter.pos.y = smoke.y;
        emitter.pos.z = smoke.z;
        EmitDust(D_L07_0025C6FC, &emitter, &self->smokeCount);
        {
            VEC4 spark;

            spark = (VEC4){pos.x + RandomRange(-0.05f, 0.05f), pos.y + RandomRange(-0.05f, 0.05f), pos.z + RandomRange(-0.05f, 0.05f)};

            emitter.config = &D_L07_0029B050;
            emitter.pos.x = spark.x;
            emitter.pos.y = spark.y;
            emitter.pos.z = spark.z;
            EmitDust(D_L07_0025C700, &emitter, &self->sparkCount);
        }
    }
}
