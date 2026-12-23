/* AcidSplat_SpawnDecal__FiPC4VEC3T1PC15CollSurfaceInfoUiUi -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves an acid decal with a random turn on the surface that was hit; on an object
 * that can carry it, the decal is attached to the object.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { float m[3][3]; } MATRIX3;
typedef struct MATRIX43 { float m[4][3]; } MATRIX43;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

/* A C++ bool: one byte that is never widened to a whole word. */
typedef struct { unsigned char value; } Bool;

typedef struct MobyModel {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyModel;

typedef struct MobyClass {
    char pad_00[0x10];
    const MobyModel *model;                 /* 0x10 */
} MobyClass;

typedef struct Moby {
    MATRIX4 mtx;                            /* 0x00 */
    const MobyClass *cls;                   /* 0x40 */
    char pad_44[0x20];
    unsigned int state;                     /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int field_0C;
    const Moby *moby;                       /* 0x10 */
    int type;                               /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct DECAL_CSRampEmitter {
    const void *config;                     /* 0x00 */
    const void *ring;                       /* 0x04 */
    const VEC3 *center;                     /* 0x08 */
    const VEC3 *axisX;                      /* 0x0C */
    const VEC3 *axisY;                      /* 0x10 */
    const void *parent;                     /* 0x14 */
} DECAL_CSRampEmitter;

typedef struct DECAL_CSRampConfig {
    char pad_00[0x20];
} DECAL_CSRampConfig;

extern DECAL_CSRampConfig D_L30_0025E958[2][3];
extern char D_L30_0025EA18[];

extern int rand(void);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle);
extern MATRIX43 *VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(MATRIX43 *out, const MATRIX4 *m, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *e, int wanted, float age, float step);
static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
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

static __inline__ int IsRemoved(const Moby *moby)
{
    return (moby->state & 1) == 0;
}

/* Whether the object is removed or in one of the states that count as such. */
static __inline__ int IsInactive(const Moby *moby)
{
    int inactive = 0;

    if ((moby->state & 0x2E) || IsRemoved(moby)) {
        inactive = 1;
    }
    return inactive;
}

/* Whether the model flags rule a decal out. */
static __inline__ int IsHidden(unsigned int flags)
{
    int hidden = 0;

    if (flags & 0x22) {
        hidden = 1;
    }
    return hidden;
}

/* Whether a decal can ride on this object at the moment. */
static __inline__ int CanCarryDecal(const Moby *moby)
{
    unsigned int flags = moby->cls->model->flags;
    Bool can;

    can.value = 0;
    if (!(unsigned char)IsInactive(moby) && !(unsigned char)IsHidden(flags)) {
        can.value = 1;
    }
    return can.value;
}

void AcidSplat_SpawnDecal__FiPC4VEC3T1PC15CollSurfaceInfoUiUi(int system, const VEC3 *pos, const VEC3 *dir,
    const CollSurfaceInfo *info, unsigned int ramp, unsigned int kind)
{
    VEC3 center;
    VEC3 axisX;
    VEC3 axisY;
    DECAL_CSRampEmitter emitter;
    float angle;

    SetVec3(&center, pos->x, pos->y, pos->z);
    angle = rand() * 4.65661287e-10f * 6.28318548f + -3.14159274f;
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&axisY, dir, &info->normal, angle);
    Cross(&axisX, &info->normal, &axisY);
    if (info->type == 2 && (info->moby->cls->model->flags & 0x10) && CanCarryDecal(info->moby)) {
        MATRIX43 toLocal;

        VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&toLocal, &info->moby->mtx, 0);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&center, &toLocal, &center);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&axisX, (const MATRIX3 *)&toLocal, &axisX);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&axisY, (const MATRIX3 *)&toLocal, &axisY);
        emitter.parent = info->moby;
    } else {
        emitter.parent = 0;
    }
    emitter.config = &D_L30_0025E958[kind][ramp];
    emitter.ring = D_L30_0025EA18;
    emitter.center = &center;
    emitter.axisX = &axisX;
    emitter.axisY = &axisY;
    EmitParticles__FiPC19DECAL_CSRampEmitteriff(system, &emitter, 1, 0.0f, 0.0f);
}
