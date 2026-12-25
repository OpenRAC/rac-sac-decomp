/* FireProjectile__7FireGun -- 956 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a shot from the muzzle of the gun, aimed at the current target, and
 * restarts the time since the last shot.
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

typedef struct FireGunState {
    char pad_000[0x28];
    struct TriggerCollection *triggers; /* 0x028 */
    char pad_02C[0x8];
    unsigned int targetIndex; /* 0x034 */
    char pad_038[0xE4];
    float timeSinceFire; /* 0x11C */
} FireGunState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    struct FireGunParams *params; /* 0x54 */
    FireGunState *state; /* 0x58 */
} Moby;

typedef struct FireGunData {
    char pad_00[0x4];
    int phase; /* 0x04 */
    float timer; /* 0x08 */
} FireGunData;

typedef struct StateMachine {
    char pad_00[0xC];
    FireGunData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct FireGun {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} FireGun;

extern const VEC3 D_L23_00244350;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int index);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int a, int b);
extern void PirateGunShot_Fire__FPC7MATRIX4P4Mobyb(const MATRIX4 *matrix, Moby *owner, int flag);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

static __inline__ void MulAdd(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void TransformPoint(VEC4 *out, const MATRIX4 *m, const VEC3 *point)
{
    MulAdd(out, &m->pos, &m->right, point->x);
    AddScaled(out, &m->up, point->y);
    AddScaled(out, &m->forward, point->z);
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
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
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around the forward axis it already holds. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, up);
}

void FireProjectile__7FireGun(FireGun *self)
{
    MATRIX4 muzzle;
    VEC4 target;
    Moby *moby = self->machine->moby;
    FireGunState *state = moby->state;

    CopyMatrix(&muzzle, &moby->matrix);
    TransformPoint(&muzzle.pos, &muzzle, &D_L23_00244350);
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(ENEMYTARGET_GetTargetMoby__FUi(state->targetIndex), &target, 0, 0);
    LookAt(&muzzle, &target, &G_UpVector);
    PirateGunShot_Fire__FPC7MATRIX4P4Mobyb(&muzzle, self->machine->moby, 0);
    state->timeSinceFire = 0.0f;
}
