/* FlingyGoo_SpawnSplat__FiPC4VEC3PC15CollSurfaceInfo -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves a splat of goo on a surface, turned at random and with one of four parts of the
 * texture. A splat on a moby that can carry decals is stored in the space of that moby.
 */

/* The result of a yes or no question. */
typedef struct { unsigned char value; } Bool;

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct { VEC3 row[4]; } MATRIX43;
typedef struct { VEC3 row[3]; } MATRIX3;

typedef struct MobyModel {
    char pad_00[0x3C];
    int flags;                              /* 0x3C */
} MobyModel;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyModel *model;                 /* 0x10 */
    char pad_14[0x37];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    const MobyType *type;                   /* 0x40 */
    char pad_44[0x20];
    int flags;                              /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int unk_0C;
    Moby *moby;                             /* 0x10 */
    int kind;                               /* 0x14 */
} CollSurfaceInfo;

typedef struct DECAL_CSRampConfig DECAL_CSRampConfig;
typedef struct DECAL_CircleVolume DECAL_CircleVolume;

typedef struct DECAL_CSUVRampEmitter {
    const DECAL_CSRampConfig *config;       /* 0x00 */
    const DECAL_CircleVolume *volume;       /* 0x04 */
    const VEC3 *center;                     /* 0x08 */
    const VEC3 *axisX;                      /* 0x0C */
    const VEC3 *axisY;                      /* 0x10 */
    const Moby *parent;                     /* 0x14 */
    float u0, v0, u1, v1;                   /* 0x18 */
} DECAL_CSUVRampEmitter;

extern const DECAL_CSRampConfig D_L03_00297BB0;
extern const DECAL_CircleVolume D_L03_00297BD0;
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(MATRIX43 *out, const MATRIX4 *m, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);

extern void EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(int system, const DECAL_CSUVRampEmitter *emitter, int count,
    float age, float step);

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    SetVec3(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 9.536743e-07f)) {
        float length = Sqrt(lengthSq);
        float scale = 1.0f / length;

        SetVec3(v, v->x * scale, v->y * scale, v->z * scale);
    }
}

static __inline__ float RandFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ int RandBool(void)
{
    return rand() & 1;
}

static __inline__ int IsInactive(int flags)
{
    return !(flags & 1);
}

static __inline__ Bool IsHidden(const Moby *moby)
{
    int flags = moby->flags;
    Bool result;

    result.value = (flags & 0x2E) || IsInactive(flags);
    return result;
}

static __inline__ Bool IsSolidNow(const Moby *moby, int flags)
{
    Bool result;

    result.value = !IsHidden(moby).value && !(flags & 0x22);
    return result;
}

void FlingyGoo_SpawnSplat__FiPC4VEC3PC15CollSurfaceInfo(int system, const VEC3 *pos, const CollSurfaceInfo *info)
{
    VEC3 point;
    VEC3 axisY;
    VEC3 axisX;
    VEC3 dir;
    DECAL_CSUVRampEmitter emitter;
    float angle;
    int modelFlags;

    SetVec3(&point, pos->x, pos->y, pos->z);
    angle = RandFloat() * 2.0f * 3.1415927f;
    dir.x = cosf(angle);
    dir.z = sinf(angle);
    dir.y = 0.0f;
    Cross(&axisY, &dir, &info->normal);
    Normalize(&axisY);
    Cross(&axisX, &info->normal, &axisY);
    emitter.config = &D_L03_00297BB0;
    emitter.volume = &D_L03_00297BD0;
    emitter.center = &point;
    emitter.axisX = &axisX;
    emitter.axisY = &axisY;
    if (RandBool()) {
        emitter.u0 = 0.0f;
        emitter.u1 = 16384.0f;
    } else {
        emitter.u0 = 16384.0f;
        emitter.u1 = 32768.0f;
    }
    if (RandBool()) {
        emitter.v0 = 0.0f;
        emitter.v1 = 16384.0f;
    } else {
        emitter.v0 = 16384.0f;
        emitter.v1 = 32768.0f;
    }
    if (info->kind == 2 && ((modelFlags = info->moby->type->model->flags) & 0x10)
        && IsSolidNow(info->moby, modelFlags).value) {
        MATRIX43 toLocal;

        VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&toLocal, &info->moby->matrix, 0);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&point, &toLocal, &point);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&axisX, (const MATRIX3 *)&toLocal, &axisX);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&axisY, (const MATRIX3 *)&toLocal, &axisY);
        emitter.parent = info->moby;
    } else {
        emitter.parent = 0;
    }
    EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(system, &emitter, 1, 0.0f, 0.0f);
}
