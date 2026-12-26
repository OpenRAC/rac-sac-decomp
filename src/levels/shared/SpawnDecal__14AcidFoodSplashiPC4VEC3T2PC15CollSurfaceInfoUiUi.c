/* SpawnDecal__14AcidFoodSplashiPC4VEC3T2PC15CollSurfaceInfoUiUi -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves a decal of the splash on the surface it hit, turned by a random angle
 * around the normal. On a living moby that can carry decals the position and axes
 * are stored in the space of that moby.
 */

typedef struct VEC3 {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
    float w;                                /* 0xC */
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX43 {
    VEC4 row[3];                            /* 0x00 */
} MATRIX43;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                        /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int unk_0C;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

typedef struct DECAL_CSRampConfig {
    float life;                             /* 0x00 */
    float fade;                             /* 0x04 */
    int unk_08[6];                          /* 0x08 */
} DECAL_CSRampConfig;

typedef struct DECAL_CSRampEmitter {
    DECAL_CSRampConfig *config;             /* 0x00 */
    void *volume;                           /* 0x04 */
    VEC3 *pos;                              /* 0x08 */
    VEC3 *binormal;                         /* 0x0C */
    VEC3 *tangent;                          /* 0x10 */
    Moby *moby;                             /* 0x14 */
} DECAL_CSRampEmitter;

typedef struct AcidFoodSplash {
    char pad_00[0x5C];
    DECAL_CSRampConfig decal;               /* 0x5C */
    char pad_7C[0x58];
    unsigned int life;                      /* 0xD4 */
} AcidFoodSplash;

extern DECAL_CSRampConfig D_L03_00296C90[];
extern char D_L03_00296CF0[];

extern int rand(void);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(MATRIX43 *out, const void *m, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int count, float a, float b);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + RandomUnit() * range;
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

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;                    /* 0x0 */
} Bool8;

static __inline__ unsigned char IsInactive(unsigned int flags)
{
    return !(flags & 1);
}

static __inline__ Bool8 IsGone(const Moby *moby)
{
    unsigned int flags = moby->flags;
    Bool8 gone;

    gone.value = 0;
    if ((flags & 0x2E) || IsInactive(flags))
        gone.value = 1;
    return gone;
}

static __inline__ Bool8 CanCarryDecal(const Moby *moby)
{
    unsigned int flags = moby->type->info->flags;
    Bool8 carries;

    carries.value = 0;
    if (!IsGone(moby).value && !(flags & 0x22))
        carries.value = 1;
    return carries;
}

void SpawnDecal__14AcidFoodSplashiPC4VEC3T2PC15CollSurfaceInfoUiUi(AcidFoodSplash *self, int system, const VEC3 *hitPos,
                                                                  const VEC3 *direction, const CollSurfaceInfo *surface,
                                                                  unsigned int first, unsigned int index)
{
    VEC3 pos;
    VEC3 binormal;
    VEC3 tangent;
    DECAL_CSRampEmitter emitter;
    float angle;

    CopyVec3(&pos, hitPos);
    angle = RandomRange(-3.14159274f, 3.14159274f);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&tangent, direction, &surface->normal, angle);
    Cross(&binormal, &surface->normal, &tangent);
    if (surface->type == 2 && (surface->moby->type->info->flags & 0x10)
        && CanCarryDecal(surface->moby).value) {
        MATRIX43 toLocal;

        VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&toLocal, surface->moby, 0);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&pos, &toLocal, &pos);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&binormal, &toLocal, &binormal);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&tangent, &toLocal, &tangent);
        emitter.moby = surface->moby;
    } else {
        emitter.moby = 0;
    }
    pos.y += 0.0075f;
    self->decal = D_L03_00296C90[first + index];
    self->decal.fade = self->decal.life = self->life;
    emitter.config = &self->decal;
    emitter.volume = D_L03_00296CF0;
    emitter.pos = &pos;
    emitter.binormal = &binormal;
    emitter.tangent = &tangent;
    EmitParticles__FiPC19DECAL_CSRampEmitteriff(system, &emitter, 1, 0.0f, 0.0f);
}
