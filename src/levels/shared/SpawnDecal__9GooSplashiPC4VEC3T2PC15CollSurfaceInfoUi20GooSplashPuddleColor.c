/* SpawnDecal__9GooSplashiPC4VEC3T2PC15CollSurfaceInfoUi20GooSplashPuddleColor -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one goo puddle decal at a hit point, turned by a random angle about
 * the surface normal. The puddle colour and a coin flip select the emitter
 * row. On a suitable moby the decal is converted into the moby's space.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1DD0A8.c.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct MATRIX3 {
    float m[3][4]; /* 0x00 */
} MATRIX3;

typedef struct MATRIX43 {
    float m[3][4]; /* 0x00 */
} __attribute__((aligned(16))) MATRIX43;

typedef struct MATRIX4 {
    float m[4][4]; /* 0x00 */
} MATRIX4;

typedef struct MobyClassInfo {
    char pad_00[0x3C];
    unsigned int flags; /* 0x3C */
} MobyClassInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClassInfo *info; /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;  /* 0x00 */
    MobyType *type;  /* 0x40 */
    char pad_44[0x20];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    int pad_0C;
    Moby *moby; /* 0x10 */
    int type;   /* 0x14 */
} CollSurfaceInfo;

typedef struct DecalParams {
    char pad_00[0x20];
} DecalParams;

typedef struct DECAL_CSRampEmitter {
    DecalParams *params; /* 0x00 */
    char *ramp;          /* 0x04 */
    VEC3 *position;      /* 0x08 */
    VEC3 *side;          /* 0x0C */
    VEC3 *direction;     /* 0x10 */
    Moby *moby;          /* 0x14 */
} DECAL_CSRampEmitter;

typedef struct Flag {
    unsigned char value;
} Flag;

extern DecalParams D_L03_002970A8[6][3];
extern char D_L03_002972E8[];

extern int rand(void);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(MATRIX43 *out, const MATRIX4 *m,
                                                                               int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int count,
                                                        float a, float b);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.6566129e-10f * range + low;
}

static __inline__ int RandomIndex(int count)
{
    return rand() % count;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ Flag IsBusy(unsigned int flags)
{
    Flag result;

    result.value = 0;
    if ((flags & 0x2E) || ((flags ^ 1) & 1))
        result.value = 1;
    return result;
}

static __inline__ Flag CanCarryDecal(const Moby *moby, unsigned int classFlags)
{
    Flag result;

    result.value = 0;
    if (!IsBusy(moby->flags).value && !(classFlags & 0x22))
        result.value = 1;
    return result;
}

void SpawnDecal__9GooSplashiPC4VEC3T2PC15CollSurfaceInfoUi20GooSplashPuddleColor(
    void *self, int system, const VEC3 *position, const VEC3 *direction, const CollSurfaceInfo *surface,
    unsigned int size, int color)
{
    VEC3 pos;
    VEC3 side;
    VEC3 dir;
    DECAL_CSRampEmitter emitter;
    MATRIX43 inverse;
    unsigned int classFlags;
    float angle;
    int row = RandomIndex(2);

    if (color == 1)
        row += 2;
    if (color == 2)
        row += 4;
    Copy3(&pos, position);
    angle = RandomFloat(-3.1415927f, 3.1415927f);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&dir, direction, &surface->normal, angle);
    Cross(&side, &surface->normal, &dir);
    if (surface->type == 2 && ((classFlags = surface->moby->type->info->flags) & 0x10) &&
        CanCarryDecal(surface->moby, classFlags).value) {
        VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&inverse, &surface->moby->matrix, 0);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&pos, &inverse, &pos);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&side, (const MATRIX3 *)&inverse, &side);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, (const MATRIX3 *)&inverse, &dir);
        emitter.moby = surface->moby;
    } else {
        emitter.moby = 0;
    }
    emitter.params = &D_L03_002970A8[row][size];
    emitter.ramp = D_L03_002972E8;
    emitter.position = &pos;
    emitter.side = &side;
    emitter.direction = &dir;
    EmitParticles__FiPC19DECAL_CSRampEmitteriff(system, &emitter, 1, 0.0f, 0.0f);
}
