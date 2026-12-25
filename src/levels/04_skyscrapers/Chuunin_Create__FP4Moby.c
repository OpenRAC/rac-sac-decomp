/* Chuunin_Create__FP4Moby -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a copy of the enemy at a valid position near it, turned towards
 * the player, and hands the copy its navigation settings and its parent. The w components
 * of the three axes are cleared twice.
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

typedef struct State {
    int unk_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const void *vtbl; /* 0x08 */
} State;

/* The state that spawns copies of the enemy. */
typedef struct ChuuninClone {
    State base; /* 0x00 */
    struct ChuuninClone *parent; /* 0x0C */
    struct Moby *children[2]; /* 0x10 */
    unsigned char spawnsLeft; /* 0x18 */
    signed char numChildren; /* 0x19 */
} ChuuninClone;

/* The navigation settings lead the parameters. */
typedef struct ChuuninParams {
    char pad_00[0x10];
    void *trigger; /* 0x10 */
    int unk_14; /* 0x14 */
    int unk_18; /* 0x18 */
    char pad_1C[0x20];
    int unk_3C; /* 0x3C */
} ChuuninParams;

typedef struct ChuuninContent {
    char pad_00[0xA4];
    ChuuninClone clone; /* 0xA4 */
} ChuuninContent;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    const struct MobyType *type; /* 0x40 */
    char pad_44[0x10];
    ChuuninParams *params; /* 0x54 */
    ChuuninContent *state; /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex; /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern const VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void Chuunin_GetSpawnPosition__FP4VEC4T0P8Navigateb(VEC4 *center, VEC4 *out, ChuuninParams *navigate, int nearby);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid,
                                                          const MATRIX4 *mtx, unsigned int flags, void *data);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(ChuuninParams *navigate, Moby *moby, int type,
                                                                       void *data);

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
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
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
    BuildBasis(m, &m->forward, up);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void SetParent(ChuuninClone *self, ChuuninClone *parent)
{
    self->parent = parent;
}

Moby *Chuunin_Create__FP4Moby(Moby *self)
{
    ChuuninParams *params = self->params;
    ChuuninContent *state = self->state;
    MATRIX4 m;
    Moby *child;

    Chuunin_GetSpawnPosition__FP4VEC4T0P8Navigateb(&self->matrix.pos, &m.pos, params, 1);
    LookAt(&m, ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex), &G_UpVector);
    SetAffine(&m);
    child = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(self->type, 0xCD7FBFA1, &m, 4, 0);
    if (child != 0) {
        ChuuninParams *childParams = child->params;
        ChuuninContent *childState = child->state;

        childParams->trigger = params->trigger;
        childParams->unk_18 = params->unk_18;
        childParams->unk_14 = params->unk_14;
        childParams->unk_3C = params->unk_3C;
        SetParent(&childState->clone, &state->clone);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(childParams, child, 0, 0);
    }
    return child;
}
