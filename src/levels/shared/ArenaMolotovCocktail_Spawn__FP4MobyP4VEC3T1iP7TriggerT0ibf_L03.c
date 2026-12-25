/* ArenaMolotovCocktail_Spawn__FP4MobyP4VEC3T1iP7TriggerT0ibf -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a molotov cocktail at a point, turned towards its landing point, and
 * throws it. Returns the new moby, or 0 when the two points are (almost) the same
 * or no moby could be created. The w components of the right and up axes are set to
 * zero twice, as in the retail code.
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
    VEC4 right;                      /* 0x00 */
    VEC4 up;                         /* 0x10 */
    VEC4 forward;                    /* 0x20 */
    VEC4 pos;                        /* 0x30 */
} MATRIX4;

struct Moby;
struct Trigger;

typedef struct MolotovParams {
    struct Moby *owner;              /* 0x00 */
} MolotovParams;

typedef struct MolotovState {
    int field_00;                    /* 0x00 */
    char pad_04[0x4];
    VEC3 velocity;                   /* 0x08 */
    VEC3 target;                     /* 0x14 */
    char pad_20[0x4];
    int landingIndex;                /* 0x24 */
    struct Moby *landingPoints;      /* 0x28 */
    char pad_2C[0x18];
    unsigned char field_44;          /* 0x44 */
    struct Trigger *trigger;         /* 0x48 */
    int triggerIndex;                /* 0x4C */
} MolotovState;

typedef struct Moby {
    MATRIX4 matrix;                  /* 0x00 */
    char pad_40[0x14];
    MolotovParams *params;           /* 0x54 */
    MolotovState *state;             /* 0x58 */
    char pad_5C[0x8];
    int flags;                       /* 0x64 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void func_L03_0D0188(VEC3 *velocity, const VEC3 *from, const VEC3 *to);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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
}

/* Scales a vector to length one; returns 0 when it is too short for that. */
static __inline__ unsigned char TryNormalize(VEC4 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return 0;
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

/* Completes a matrix whose forward axis is set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->pos.w = 1.0f;
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

Moby *ArenaMolotovCocktail_Spawn__FP4MobyP4VEC3T1iP7TriggerT0ibf(Moby *owner, VEC3 *from, VEC3 *to,
    int triggerIndex, struct Trigger *trigger, Moby *landingPoints, int landingIndex, int flag, float scale)
{
    MATRIX4 matrix;
    Moby *moby;

    Subtract(&matrix.forward, to, from);
    if (!TryNormalize(&matrix.forward))
        return 0;
    BuildBasis(&matrix, &G_UpVector);
    Copy3((VEC3 *)&matrix.pos, from);
    SetAffine(&matrix);

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x8D69EDA1, 0x8D69EDA1, &matrix, 0);
    if (moby != 0) {
        MolotovState *state = moby->state;
        MolotovParams *params = moby->params;

        Copy3(&state->target, to);
        func_L03_0D0188(&state->velocity, (const VEC3 *)&matrix.pos, &state->target);
        state->landingIndex = landingIndex;
        state->landingPoints = landingPoints;
        state->field_44 = flag;
        state->triggerIndex = triggerIndex;
        state->trigger = trigger;
        moby->flags &= ~0x10;
        params->owner = owner;
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, scale, scale, scale);
        state->field_00 = 0;
    }
    return moby;
}
