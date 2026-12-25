/* ArenaAmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0 -- 996 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a small amoeboid that a bigger one spews from a position: copies the parent's settings,
 * starts its spewed state and emits a cone of particles.
 * The direction to the target is computed first and then replaced by the parent's own forward axis,
 * so its value is never used, as in the retail code. The last components of the first three
 * matrix rows are written twice, also as in the retail code.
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

struct Moby;

typedef struct MobyType {
    char pad_00[0x14];
    int (*init)(struct Moby *moby); /* 0x14 */
} MobyType;

typedef struct Navigate {
    char pad_00[0x10];
    int field_10; /* 0x10 */
    int field_14; /* 0x14 */
    int field_18; /* 0x18 */
    char pad_1C[0x16];
    unsigned char field_32; /* 0x32 */
} Navigate;

typedef struct StateMachine {
    char pad_00[0xE0];
} StateMachine;

typedef struct State {
    char pad_00[0x150];
} State;

typedef struct AmoeboidState {
    char pad_000[0x20];
    struct Moby *controller; /* 0x020 */
    char pad_024[0x2C];
    StateMachine machine; /* 0x050 */
    State spewed; /* 0x130 */
    struct Moby *parent; /* 0x280 */
} AmoeboidState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x10];
    Navigate *params; /* 0x54 */
    AmoeboidState *state; /* 0x58 */
    char pad_5C[0x8];
    int flags; /* 0x64 */
} Moby;

typedef struct STREAK_ConeEmitter {
    VEC3 pos; /* 0x00 */
    char pad_0C[0x8];
    VEC3 direction; /* 0x14 */
} STREAK_ConeEmitter;

extern const VEC3 G_UpVector;
extern STREAK_ConeEmitter D_L03_00294A70;
extern int D_L03_00294A98;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void SetParent__25ArenaAmoeboidSmall_SpewedP4Moby(State *self, Moby *parent);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int group, const STREAK_ConeEmitter *emitter, int count, float a, float b);

/* Normalizes a vector, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC4 *v, const VEC4 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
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

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC3 *pos)
{
    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
    m->pos.w = 1.0f;
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

static __inline__ int Succeeded(int result)
{
    return result == 1;
}

Moby *ArenaAmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0(Moby *self, const VEC3 *pos, const VEC3 *target, Navigate *navigate, Moby *controller)
{
    MATRIX4 m;
    Moby *moby;

    m.forward.x = target->x - pos->x;
    m.forward.y = 0.0f;
    m.forward.z = target->z - pos->z;
    NormalizeOr(&m.forward, &self->matrix.forward);
    BuildBasis(&m, &self->matrix.forward, &G_UpVector);
    SetPosition(&m, pos);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xF1B2B8B2, 0xF1B2B8B2, &m, 0);
    if (moby != 0) {
        Navigate *params = moby->params;
        AmoeboidState *state = moby->state;

        params->field_18 = navigate->field_18;
        params->field_14 = navigate->field_14;
        params->field_32 = navigate->field_32;
        params->field_10 = navigate->field_10;
        if (!Succeeded(moby->type->init(moby))) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            return 0;
        }
        moby->flags &= ~0x20;
        moby->flags &= ~0x10;
        SetActiveState__12StateMachineP5State(&state->machine, &state->spewed);
        SetParent__25ArenaAmoeboidSmall_SpewedP4Moby(&state->spewed, self);
        state->controller = controller;
        state->parent = self;
        Copy3(&D_L03_00294A70.direction, (const VEC3 *)&moby->matrix.forward);
        Copy3(&D_L03_00294A70.pos, pos);
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00294A98, &D_L03_00294A70, 15, 0.0f, 0.0f);
    }
    return moby;
}
