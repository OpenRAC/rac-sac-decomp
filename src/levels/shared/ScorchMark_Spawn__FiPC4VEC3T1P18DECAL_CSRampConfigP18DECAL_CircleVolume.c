/* ScorchMark_Spawn__FiPC4VEC3T1P18DECAL_CSRampConfigP18DECAL_CircleVolume -- 1160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a surface behind a point and leaves a scorch mark decal on it. A mark
 * on a moby that can carry decals is stored in the space of that moby.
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

extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8,
    unsigned int arg9);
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

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    SetVec3(out, a->x + b->x * scale, a->y + b->y * scale, a->z + b->z * scale);
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    SetVec3(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ Bool IsNearZero(float value)
{
    Bool result;

    result.value = fabsf(value) <= 0.00001f;
    return result;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 9.536743e-07f)) {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        SetVec3(v, v->x * scale, v->y * scale, v->z * scale);
    }
}

static __inline__ int IsMobySurface(const CollSurfaceInfo *info)
{
    return info->kind == 2;
}

/* The world itself and the mobys that behave like scenery take scorch marks. */
static __inline__ Bool TakesScorchMark(const CollSurfaceInfo *info)
{
    Bool result;

    result.value = !IsMobySurface(info) || info->moby->type->category == 5 || info->moby->type->category == 4
        || info->moby->type->category == 6;
    return result;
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

void ScorchMark_Spawn__FiPC4VEC3T1P18DECAL_CSRampConfigP18DECAL_CircleVolume(int system, const VEC3 *pos,
    const VEC3 *normal, DECAL_CSRampConfig *config, DECAL_CircleVolume *volume)
{
    CollSurfaceInfo info;
    VEC3 origin;
    VEC3 dir;
    float distance = 50.0f;

    AddScaled(&origin, pos, normal, 0.3f);
    SetVec3(&dir, -normal->x, -normal->y, -normal->z);
    info.kind = 0;
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &origin, &dir, 10.0f,
            0x28, 0, 0, 0)
        && info.kind != 0 && TakesScorchMark(&info).value) {
        int modelFlags;
        VEC3 point;
        VEC3 axisY;
        VEC3 axisX;
        DECAL_CSUVRampEmitter emitter;

        AddScaled(&point, &origin, &dir, distance - 0.02f);
        Cross(&axisY, &G_AtVector, &info.normal);
        if (IsNearZero(LengthSq(&axisY)).value) {
            Cross(&axisY, &G_UpVector, &info.normal);
        }
        Normalize(&axisY);
        Cross(&axisX, &info.normal, &axisY);
        emitter.config = config;
        emitter.volume = volume;
        emitter.center = &point;
        emitter.axisX = &axisX;
        emitter.axisY = &axisY;
        emitter.u0 = 0.0f;
        emitter.u1 = 32768.0f;
        if (rand() & 1) {
            emitter.v0 = 0.0f;
            emitter.v1 = 16384.0f;
        } else {
            emitter.v0 = 16384.0f;
            emitter.v1 = 32768.0f;
        }
        if (info.kind == 2 && ((modelFlags = info.moby->type->model->flags) & 0x10)
            && IsSolidNow(info.moby, modelFlags).value) {
            MATRIX43 toLocal;

            VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&toLocal, &info.moby->matrix, 0);
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&point, &toLocal, &point);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&axisX, (const MATRIX3 *)&toLocal, &axisX);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&axisY, (const MATRIX3 *)&toLocal, &axisY);
            emitter.parent = info.moby;
        } else {
            emitter.parent = 0;
        }
        EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(system, &emitter, 1, 0.0f, 0.0f);
    }
}
