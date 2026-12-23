/* FireProjectile__24LizardThug_FiresuperShotPC4VEC3 -- 1376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the super shot at the target: one shot straight ahead and a ring of ten
 * more spread around it, each with its charge.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct BehaviorOwner {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} BehaviorOwner;

typedef struct FireSuperShot {
    char pad_00[4];
    BehaviorOwner *owner;           /* 0x04 */
} FireSuperShot;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern float cosf(float x);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern Moby *ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1(Moby *moby, const VEC3 *position, const VEC3 *direction);
extern void ArenaLizardThugShot_FireCharge__FP4MobyPC4VEC3T1(Moby *shot, const VEC3 *position, const VEC3 *direction);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

static __inline__ void AddScaled(VEC3 *v, const VEC4 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ void Add(VEC3 *v, const VEC4 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ unsigned char SafeNormalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inv;

    if (lengthSq < 9.53674316e-07f) {
        return 0;
    }
    length = sqrtf(lengthSq);
    inv = 1.0f / length;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void NormalizeFast(VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, forward);
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

void FireProjectile__24LizardThug_FiresuperShotPC4VEC3(FireSuperShot *self, const VEC3 *position)
{
    Moby *moby = self->owner->moby;
    VEC4 direction;
    VEC4 toTarget;
    Moby *shot;
    int i;

    Copy3(&direction, &moby->matrix.forward);
    Subtract(&toTarget, ENEMYTARGET_GetTargetPos__FUi(0), position);
    toTarget.y += 0.35f;
    if (!SafeNormalize(&direction)) {
        return;
    }
    if (!SafeNormalize(&toTarget)) {
        return;
    }
    direction.y = toTarget.y;
    shot = ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1(moby, position, (const VEC3 *)&direction);
    ArenaLizardThugShot_FireCharge__FP4MobyPC4VEC3T1(shot, position, (const VEC3 *)&direction);
    for (i = 0; i < 10; i++) {
        MATRIX4 basis;
        float angle = i * 36.0f * 3.14159274f / 180.0f - 3.14159274f;
        float sine, cosine;

        SinCos(angle, &sine, &cosine);
        sine *= 0.35f;
        cosine *= 0.35f;
        BuildBasis(&basis, &direction, &G_UpVector);
        {
            VEC3 spread = {0.0f, 0.0f, 0.0f};

            AddScaled(&spread, &basis.up, sine * 0.5f);
            AddScaled(&spread, &basis.right, cosine * 1.25f);
            Add(&spread, &direction);
            NormalizeFast(&spread);
            shot = ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1(moby, position, &spread);
            ArenaLizardThugShot_FireCharge__FP4MobyPC4VEC3T1(shot, position, (const VEC3 *)&direction);
        }
    }
}
