/* Update__13CPShootTargetf -- 2048 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the cactus pirate towards its target, starts the shooting animation when
 * its delay has passed, and fires a shot (a big one for the big pirate) from the
 * muzzle; the first kind of pirate shoots in bursts of three.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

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

typedef struct AnimInstance {
    char pad_00[0x10];
    float speed; /* 0x10 */
} AnimInstance;

typedef struct EnemyParams {
    char pad_00[0x8];
    VEC2 turnVelocity; /* 0x08 */
} EnemyParams;

typedef struct EnemyState {
    char pad_000[0x110];
    unsigned int target; /* 0x110 */
} EnemyState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x2];
    AnimInstance *anim; /* 0x48 */
    char pad_4C[0x8];
    EnemyParams *params; /* 0x54 */
    EnemyState *state; /* 0x58 */
} Moby;

typedef struct ShootTargetData {
    unsigned char shots; /* 0x00 */
    unsigned char shooting; /* 0x01 */
} ShootTargetData;

typedef struct Behavior {
    char pad_00[0xC];
    ShootTargetData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} Behavior;

typedef struct CPShootTarget {
    int unk_00;
    Behavior *behavior; /* 0x04 */
    int unk_08;
    float timer; /* 0x0C */
} CPShootTarget;

typedef struct ShotConfig {
    int unk_00;
    int unk_04;
    unsigned int shot; /* 0x08 */
} ShotConfig;

struct SpringParams;

extern const VEC3 G_UpVector;
extern const VEC3 D_L27_00242598;
extern const float D_L27_002425A8[];
extern const struct SpringParams D_L27_002425E8;
extern const ShotConfig D_L27_00242658[];

extern float sqrtf(float x);
extern int rand(void);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int index);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void CactusPirateBigShot_Fire__FPC7MATRIX4P4MobyUi(const MATRIX4 *matrix, Moby *owner, unsigned int shot);
extern void CactusPirateShot_Fire__FPC7MATRIX4P4MobyUi(const MATRIX4 *matrix, Moby *owner, unsigned int shot);
extern void GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(MATRIX4 *matrix, VEC2 *velocity, const VEC2 *direction, const struct SpringParams *spring);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Takes a point from the space of a matrix to the world. */
static __inline__ void TransformPoint(VEC4 *out, const MATRIX4 *m, const VEC3 *point)
{
    AddScaled(out, &m->pos, &m->right, point->x);
    AddScaled(out, out, &m->up, point->y);
    AddScaled(out, out, &m->forward, point->z);
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

static __inline__ void FlatSubtract(VEC2 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Normalizes a flat vector and returns its former length. */
static __inline__ float Normalize2(VEC2 *out, const VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    return length;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.65661287e-10f * range + low;
}

void Update__13CPShootTargetf(CPShootTarget *self, float deltaTime)
{
    ShootTargetData *data = self->behavior->data;
    Moby *moby = self->behavior->moby;
    EnemyParams *params = moby->params;
    EnemyState *state = moby->state;

    if (data->shooting == 1) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.0666666701f) {
            MATRIX4 muzzle;
            VEC3 target;

            TransformPoint(&muzzle.pos, &moby->matrix, &D_L27_00242598);
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(ENEMYTARGET_GetTargetMoby__FUi(state->target), &target, 0, 0);
            if (moby->mode == 2) {
                target.y += 1.0f;
                LookAt(&muzzle, &target, &G_UpVector);
                CactusPirateBigShot_Fire__FPC7MATRIX4P4MobyUi(&muzzle, moby, D_L27_00242658[moby->mode].shot);
                self->timer = 0.0f;
            } else {
                LookAt(&muzzle, &target, &G_UpVector);
                CactusPirateShot_Fire__FPC7MATRIX4P4MobyUi(&muzzle, moby, D_L27_00242658[moby->mode].shot);
                self->timer = 0.0f;
            }
            data->shooting = 0;
        }
    } else if (data->shooting == 0) {
        VEC2 direction;

        if (MOBY_GetMobyAnim__FPC4Moby(moby) == 7 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (moby->mode == 1) {
                if (++data->shots < 3) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
                    moby->anim->speed = RandomRange(0.85f, 1.0f);
                    data->shooting = 1;
                    return;
                }
                data->shots = 0;
            }
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        }
        FlatSubtract(&direction, ENEMYTARGET_GetTargetPos__FUi(state->target), &moby->matrix.pos);
        Normalize2(&direction, &direction);
        GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(
            &moby->matrix, &params->turnVelocity, &direction, &D_L27_002425E8);
        if (self->timer >= D_L27_002425A8[moby->mode]) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
            data->shooting = 1;
        }
    }
}
