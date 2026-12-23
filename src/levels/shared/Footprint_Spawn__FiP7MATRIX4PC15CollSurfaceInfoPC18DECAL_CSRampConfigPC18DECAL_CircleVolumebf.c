/* Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves a footprint decal on a surface: the decal lies along the foot, just off
 * its centre, and follows the moby it was made on when that moby can carry it.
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

typedef struct MATRIX43 {
    float m[12];
} __attribute__((aligned(16))) MATRIX43;

typedef struct Bool8 {
    unsigned char value;
} Bool8;

struct DECAL_CSRampConfig;
struct DECAL_CircleVolume;

typedef struct CollisionInfo {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;   /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    char pad_0C[4];
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
} CollSurfaceInfo;

typedef struct DECAL_CSRampEmitter {
    const struct DECAL_CSRampConfig *config;    /* 0x00 */
    const struct DECAL_CircleVolume *volume;    /* 0x04 */
    VEC3 *position;             /* 0x08 */
    VEC3 *side;                 /* 0x0C */
    VEC3 *direction;            /* 0x10 */
    Moby *moby;                 /* 0x14 */
} DECAL_CSRampEmitter;

extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(MATRIX43 *out, const MATRIX4 *m, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int count, float f0, float f1);

static __inline__ void Copy(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ int IsHidden(unsigned int flags)
{
    return !(flags & 1);
}

static __inline__ unsigned char IsInactive(const Moby *moby)
{
    unsigned int flags = moby->flags;
    Bool8 inactive;

    inactive.value = 0;
    if ((flags & 0x2E) || IsHidden(flags))
        inactive.value = 1;
    return inactive.value;
}

static __inline__ unsigned char CanCarryDecal(const Moby *moby)
{
    unsigned int flags = moby->type->collision->flags;
    Bool8 result;

    result.value = 0;
    if (!IsInactive(moby) && !(flags & 0x22))
        result.value = 1;
    return result.value;
}

void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
    int system, const MATRIX4 *matrix, const CollSurfaceInfo *info, const struct DECAL_CSRampConfig *config,
    const struct DECAL_CircleVolume *volume, int alongUp, float scale)
{
    VEC3 position;
    VEC3 direction;
    VEC3 side;
    DECAL_CSRampEmitter emitter;

    Copy(&position, &matrix->row[3]);
    if (alongUp) {
        Copy(&direction, &matrix->row[1]);
        Negate(&direction, &direction);
        Cross(&side, &info->normal, &direction);
    } else {
        Negate(&direction, (const VEC3 *) &matrix->row[0]);
        Cross(&side, &info->normal, &direction);
    }
    AddScaled(&position, &position, (const VEC3 *) &matrix->row[2], 0.0f);
    AddScaled(&position, &position, &direction, 0.1f);
    if (info->type == 2 && (info->moby->type->collision->flags & 0x10) && CanCarryDecal(info->moby)) {
        MATRIX43 inverse;

        VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&inverse, &info->moby->matrix, 0);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&position, &inverse, &position);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&side, &inverse, &side);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&direction, &inverse, &direction);
        emitter.moby = info->moby;
    } else {
        emitter.moby = 0;
    }
    emitter.config = config;
    emitter.volume = volume;
    emitter.position = &position;
    emitter.side = &side;
    emitter.direction = &direction;
    EmitParticles__FiPC19DECAL_CSRampEmitteriff(system, &emitter, 1, scale, 0.0f);
}
