/* Arena2CartKnives_SendFlying__FP4MobyPC4VEC3P4VEC3 -- 1556 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws the knives at a target, or away from a point when there is no target: starts their
 * parabola and ribbon and turns them along the flight. The knives are destroyed when the
 * direction has no length.
 * The height difference is stored in the direction and at once replaced by zero.
 * The result of the parabola setup is not checked.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyType MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct ParabolaConfig {
    char pad_00[0x34];
    VEC3 velocity;                  /* 0x34 */
    char pad_40[0xC];
} ParabolaConfig;

typedef struct RibbonGroup {
    int unk_00;
} RibbonGroup;

typedef struct KnivesState {
    float scale;                    /* 0x00 */
    float unk_04;
    int unk_08;
    ParabolaConfig path;            /* 0x0C */
    RibbonGroup ribbon;             /* 0x58 */
} KnivesState;

struct RibbonSettings;

extern const VEC3 G_UpVector;
typedef struct RibbonSystem {
    int id;                         /* 0x00 */
} RibbonSystem;

extern RibbonSystem g_arena2CartKnife_ribbonSys;
extern const struct RibbonSettings D_L09_00292B88;
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    RibbonGroup *group, int system, const struct RibbonSettings *settings);
extern void Arena2CartKnives_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(
    RibbonGroup *group, const VEC3 *start, const VEC3 *end);
extern int MU_Parabola_PrepareConfig_normal__FP17MU_ParabolaConfigPC4VEC3T1f(
    ParabolaConfig *config, const VEC3 *origin, const VEC3 *velocity, float gravity);
extern int MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(
    ParabolaConfig *config, const VEC3 *origin, const VEC3 *target, float speed, float gravity);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int rand(void);
extern float sqrtf(float x);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.65661287e-10f * range + low;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Flattens a direction and gives it unit length; fails when it has none. */
static __inline__ unsigned char NormalizeFlat(VEC3 *v)
{
    float len2;
    float inv;

    v->y = 0.0f;
    len2 = v->x * v->x + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->z = inv * v->z;
    return 1;
}

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static __inline__ void ScaleMatrix(MATRIX4 *m, float s)
{
    Scale(&m->right, s);
    Scale(&m->up, s);
    Scale(&m->forward, s);
}

static __inline__ void SetDirection(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

static __inline__ void NormalizeDirection(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

void Arena2CartKnives_SendFlying__FP4MobyPC4VEC3P4VEC3(Moby *self, const VEC3 *from, VEC3 *target)
{
    KnivesState *state = self->state;
    float strength = RandomRange(0.95f, 1.05f);
    float speed = strength * 11.0f;
    VEC3 direction;
    VEC3 tip;

    self->timer = 0.0f;
    if (target != 0) {
        Subtract(&direction, target, (const VEC3 *)&self->matrix.pos);
        if (!NormalizeFlat(&direction)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        direction.x *= speed;
        direction.z *= speed;
        direction.y = strength * 5.5f;
        MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(
            &state->path, (const VEC3 *)&self->matrix.pos, target, speed, -9.8f);
    } else {
        Subtract(&direction, (const VEC3 *)&self->matrix.pos, from);
        if (!NormalizeFlat(&direction)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        direction.x *= speed;
        direction.z *= speed;
        direction.y = strength * 5.5f;
        MU_Parabola_PrepareConfig_normal__FP17MU_ParabolaConfigPC4VEC3T1f(
            &state->path, (const VEC3 *)&self->matrix.pos, &direction, -9.8f);
    }
    state->unk_04 = RandomRange(0.4f, 0.7f);
    SetDirection(&self->matrix.forward, &direction);
    NormalizeDirection(&self->matrix.forward);
    BuildBasis(&self->matrix, &self->matrix.forward, &G_UpVector);
    ScaleMatrix(&self->matrix, state->scale);
    self->mode = 1;
    AddScaled(&tip, (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.forward, 0.15f);
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
        &state->ribbon, g_arena2CartKnife_ribbonSys.id, &D_L09_00292B88);
    Arena2CartKnives_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(
        &state->ribbon, &tip, (const VEC3 *)&self->matrix.forward);
}
