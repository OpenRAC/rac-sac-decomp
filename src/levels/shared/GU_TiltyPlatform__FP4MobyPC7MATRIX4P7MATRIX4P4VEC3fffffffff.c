/* GU_TiltyPlatform__FP4MobyPC7MATRIX4P7MATRIX4P4VEC3fffffffff -- 1236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tilts a platform with a damped spring: its up vector is pulled toward the
 * one of the base matrix and, while the player stands on the platform, toward
 * the player. The tilt is limited on both horizontal axes of the base, where
 * the velocity bounces back at a tenth, and is blended into the matrix.
 * The vertical part of both differences is computed and stored, then
 * overwritten with zero; the retail performs both stores.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_016A98.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 v;
    float w;
} VEC4;

typedef struct {
    VEC4 left;  /* 0x00 */
    VEC4 up;    /* 0x10 */
    VEC4 fwd;   /* 0x20 */
    VEC4 pos;   /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;               /* 0x030 */
    char pad_3C[0x1F0];
    Moby *ground;           /* 0x22C */
    char pad_230[8];
    float unk_238;          /* 0x238 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern void VEC_InvertMat3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnum(MATRIX4 *out, const MATRIX4 *m, int hint);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *fwd, const VEC3 *up, const VEC3 *at, const VEC3 *side);
extern void Quat_Matrix4Slerp__FP7MATRIX4N20f(MATRIX4 *out, MATRIX4 *a, MATRIX4 *b, float t);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return;
    length = Sqrt(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void MakeBasis(MATRIX4 *out, const VEC3 *up, const MATRIX4 *base)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&out->left.v, &out->fwd.v, up, &base->fwd.v, &base->left.v);
    Copy(&out->up.v, up);
}

void GU_TiltyPlatform__FP4MobyPC7MATRIX4P7MATRIX4P4VEC3fffffffff(Moby *moby, const MATRIX4 *base, MATRIX4 *matrix, VEC3 *velocity,
                 float playerPull, float blend, float spring, float damping, float maxHeight,
                 float maxX, float minX, float maxZ, float minZ)
{
    MATRIX4 target;
    VEC3 force;
    VEC3 pull;
    VEC3 up;
    MATRIX4 inverse;

    if (g_pActivePlayer->ground == moby && g_pActivePlayer->unk_238 <= maxHeight) {
        Sub(&force, &g_pActivePlayer->pos, &base->pos.v);
        force.y = 0.0f;
        Scale(&force, &force, playerPull);
    } else {
        Set(&force, 0.0f, 0.0f, 0.0f);
    }
    Sub(&pull, &base->up.v, &matrix->up.v);
    pull.y = 0.0f;
    Scale(&pull, &pull, spring);
    Add(&force, &force, &pull);
    Scale(velocity, velocity, damping);
    Add(velocity, velocity, &force);
    Add(&up, &matrix->up.v, velocity);
    VEC_InvertMat3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnum(&inverse, base, 0);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&up, &inverse, &up);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(velocity, &inverse, velocity);
    Normalize(&up);
    if (up.x > maxX) {
        up.x = maxX;
        if (velocity->x > 0.0f)
            velocity->x *= -0.1f;
    }
    if (up.x < -minX) {
        up.x = -minX;
        if (velocity->x < 0.0f)
            velocity->x *= -0.1f;
    }
    if (up.z > maxZ) {
        up.z = maxZ;
        if (velocity->z > 0.0f)
            velocity->z *= -0.1f;
    }
    if (up.z < -minZ) {
        up.z = -minZ;
        if (velocity->z < 0.0f)
            velocity->z *= -0.1f;
    }
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&up, base, &up);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(velocity, base, velocity);
    Normalize(&up);
    MakeBasis(&target, &up, base);
    target.left.w = 0.0f;
    target.up.w = 0.0f;
    target.fwd.w = 0.0f;
    target.pos.w = 1.0f;
    Quat_Matrix4Slerp__FP7MATRIX4N20f(matrix, matrix, &target, blend);
}
