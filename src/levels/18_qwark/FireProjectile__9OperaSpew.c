/* FireProjectile__9OperaSpew -- 968 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches a small alien from the muzzle of the moby, turned towards the target at the
 * height of the moby, to a point three quarters of the way to the target.
 * The w components of the three matrix axes are cleared twice. The offset to the
 * target is stored and not read back.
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

typedef struct OperaSharedExposedData {
    int field_00; /* 0x00 */
} OperaSharedExposedData;

typedef struct EnemyState {
    char pad_00[0x24];
    OperaSharedExposedData exposed; /* 0x24 */
    char pad_28[0xC];
    unsigned int target; /* 0x34 */
} EnemyState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    EnemyState *state; /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct OperaSpewConfig {
    char pad_00[0x20];
    VEC3 muzzle; /* 0x20 */
} OperaSpewConfig;

typedef struct OperaSpew {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
    char pad_08[0x4];
    const OperaSpewConfig *config; /* 0x0C */
} OperaSpew;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern const VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC4 *pos);
extern void OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(const MATRIX4 *matrix, VEC4 *target, const OperaSharedExposedData *exposed);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* Moves a point of the matrix into the world. */
static __inline__ void TransformPoint(VEC4 *out, const MATRIX4 *m, const VEC3 *point)
{
    AddScaled(out, &m->pos, &m->right, point->x);
    AddScaled(out, out, &m->up, point->y);
    AddScaled(out, out, &m->forward, point->z);
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The same two operations in the horizontal plane. */
static __inline__ void SubtractFlat(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void AddScaledFlat(VEC4 *out, const VEC4 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->z = a->z + b->z * s;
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

/* Completes an upright matrix around its forward axis. */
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

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void FireProjectile__9OperaSpew(OperaSpew *self)
{
    Moby *moby = self->machine->moby;
    const OperaSpewConfig *config = self->config;
    EnemyState *state = moby->state;
    MATRIX4 matrix;
    VEC4 aim;
    VEC4 landing;
    VEC4 path;
    const VEC4 *target;

    TransformPoint(&matrix.pos, &moby->matrix, &config->muzzle);
    target = ENEMYTARGET_GetTargetPos__FUi(state->target);
    aim.x = target->x;
    aim.z = target->z;
    aim.y = moby->matrix.pos.y;
    LookAt(&matrix, &aim, &G_UpVector);
    SetAffine(&matrix);

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(state->target, &landing);
    landing.y = moby->matrix.pos.y;
    SubtractFlat(&path, &landing, &moby->matrix.pos);
    AddScaledFlat(&landing, &moby->matrix.pos, &path, 0.75f);
    OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(&matrix, &landing, &state->exposed);
}
