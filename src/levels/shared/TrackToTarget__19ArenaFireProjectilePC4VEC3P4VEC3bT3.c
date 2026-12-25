/* TrackToTarget__19ArenaFireProjectilePC4VEC3P4VEC3bT3 -- 1240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the enemy so that its muzzle points at the target, reports the muzzle position,
 * and remembers when the enemy has come to face the target.
 * The height difference is stored and then replaced by zero, as in the retail code.
 * The x and y of the muzzle are stored once before the offset is added, and the height
 * of both normalized facing directions is stored and never read.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    float m[3][3];
} MATRIX3;

typedef struct SpringParams {
    float stiffness; /* 0x00 */
    float damping; /* 0x04 */
    float limit; /* 0x08 */
} SpringParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct FireData {
    char pad_00[0x10];
    float turnAngle; /* 0x10 */
    float turnSpeed; /* 0x14 */
    char pad_18[0x4];
    unsigned char facingTarget; /* 0x1C */
} FireData;

typedef struct SlowMo {
    float scale; /* 0x00 */
} SlowMo;

typedef struct BehaviorOwner {
    char pad_00[0xC];
    struct FireData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
    SlowMo slowMo; /* 0x14 */
} BehaviorOwner;

typedef struct MoveConfig {
    char pad_00[0xC];
    SpringParams turn; /* 0x0C */
} MoveConfig;

typedef struct FireConfig {
    char pad_00[0x20];
    const MoveConfig *move; /* 0x20 */
    int bone; /* 0x24 */
    VEC3 offset; /* 0x28 */
} FireConfig;

typedef struct AimConfig {
    char pad_00[0x18];
    float minFacing; /* 0x18 */
} AimConfig;

typedef struct ArenaFireProjectile {
    char pad_00[0x4];
    BehaviorOwner *owner; /* 0x04 */
    char pad_08[0x8];
    const FireConfig *config; /* 0x10 */
    const AimConfig *aim; /* 0x14 */
} ArenaFireProjectile;

extern float sqrtf(float x);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *out, unsigned int bone);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *angle, float *speed, const VEC3 *direction, const SpringParams *spring);
extern void func_L03_155980(const SpringParams *spring, const SlowMo *slowMo, SpringParams *out);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void GetNormalized(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / Length(v);

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ float DotXZ(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

/* Turns an offset the way the enemy faces. */
#define ROTATE_BY_MOBY(offset, moby) \
    { \
        MATRIX3 rotation; \
        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, &(moby)->matrix); \
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3((offset), &rotation, (offset)); \
    }

void TrackToTarget__19ArenaFireProjectilePC4VEC3P4VEC3bT3(ArenaFireProjectile *self, const VEC3 *target, VEC3 *muzzlePos, int track, int keepTracking)
{
    FireData *data = self->owner->data;
    Moby *moby = self->owner->moby;
    SlowMo *slowMo = &self->owner->slowMo;
    VEC3 aim;
    VEC3 offset;

    Copy3(&aim, target);
    if (self->config->bone != -1) {
        MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(moby, &offset, self->config->bone);
        Add(&offset, &self->config->offset);
        ROTATE_BY_MOBY(&offset, moby);
    } else {
        Copy3(&offset, &self->config->offset);
        ROTATE_BY_MOBY(&offset, moby);
    }
    {
        VEC3 muzzle;
        VEC3 direction;
        VEC3 facing;

        Copy3(&muzzle, (const VEC3 *)&moby->matrix.pos);
        Add(&muzzle, &offset);
        if (muzzlePos != 0) {
            Copy3(muzzlePos, &muzzle);
        }
        Subtract(&aim, &aim, &offset);
        Subtract(&direction, &aim, (const VEC3 *)&moby->matrix.pos);
        direction.y = 0.0f;
        Normalize(&direction);
        GetNormalized(&facing, (const VEC3 *)&moby->matrix.forward);
        if ((track && !data->facingTarget)
            || (keepTracking && data->facingTarget
                && DotXZ(&direction, &facing) >= self->aim->minFacing + (1.0f - self->aim->minFacing) * 0.5f)) {
            SpringParams spring;
            VEC3 newFacing;
            float length;

            func_L03_155980(&self->config->move->turn, slowMo, &spring);
            length = Length((const VEC3 *)&moby->matrix.forward);
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->matrix, &data->turnAngle, &data->turnSpeed, &direction, &spring);
            Scale((VEC3 *)&moby->matrix.forward, (const VEC3 *)&moby->matrix.forward, length);
            Scale((VEC3 *)&moby->matrix.right, (const VEC3 *)&moby->matrix.right, length);
            GetNormalized(&newFacing, (const VEC3 *)&moby->matrix.forward);
            if (DotXZ(&direction, &newFacing) >= self->aim->minFacing) {
                data->facingTarget = 1;
            }
        }
    }
}
