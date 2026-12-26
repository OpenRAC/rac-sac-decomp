/* ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0 -- 980 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a small amoeboid of the arena off its parent: creates it facing the way it is thrown, hands it the parent's
 * navigation and starts its budded state. Returns the new moby, or 0 when it cannot be created.
 *
 * The forward axis is copied onto itself, with a w that is not set yet, and the w of the left and up axes is cleared
 * twice: the retail code performs these copies and stores too.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 left, up, at, pos; } MATRIX4;
typedef struct GooSplashConfig { int data[6]; } GooSplashConfig;

struct Moby;

typedef struct MobyType {
    char pad_00[0x14];
    int (*init)(struct Moby *moby); /* 0x14 */
} MobyType;

typedef struct Navigate {
    char pad_00[0x10];
    int unk_10;             /* 0x10 */
    int unk_14;             /* 0x14 */
    int unk_18;             /* 0x18 */
    char pad_1C[0x16];
    unsigned char unk_32;   /* 0x32 */
} Navigate;

typedef struct BuddedData {
    struct Moby *parent;    /* 0x00 */
    VEC3 offset;            /* 0x04 */
} BuddedData;

typedef struct TransientData {
    char pad_00[0xC];
    BuddedData *data;       /* 0x0C */
} TransientData;

typedef struct State {
    int unk_00;
    TransientData *transient; /* 0x04 */
    char pad_08[8];
} State;

typedef struct StateMachine {
    char pad_00[0xE0];
} StateMachine;

typedef struct AmoeboidState {
    char pad_00[0x20];
    struct Moby *controller; /* 0x20 */
    char pad_24[0x2C];
    StateMachine machine;   /* 0x50 */
    State spewed;           /* 0x130 */
    State budded;           /* 0x140 */
    char pad_150[0x130];
    struct Moby *parent;    /* 0x280 */
} AmoeboidState;

typedef struct Moby {
    MATRIX4 mat;
    MobyType *type;         /* 0x40 */
    char pad_44[0x10];
    Navigate *navigate;     /* 0x54 */
    AmoeboidState *state;   /* 0x58 */
    char pad_5C[8];
    int flags;              /* 0x64 */
} Moby;

extern const VEC3 G_UpVector;
extern const GooSplashConfig D_L03_002D46A8;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char flags);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GooSplash_Spawn__FP4MobyPC15GooSplashConfig(Moby *moby, const GooSplashConfig *config);

#define ARENA_AMOEBOID_SMALL 0xF1B2B8B2

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v) { out->x = v->x; out->y = v->y; out->z = v->z; out->w = v->w; }

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Unit vector along v, or the fallback when v is too short. */
static __inline__ void NormalizeOr(VEC4 *out, const VEC4 *v, const VEC4 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.5367431640625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *at, const VEC3 *up)
{
    Copy4(&m->at, at);
    Cross(&m->left, up, &m->at);
    m->left.w = 0.0f;
    Normalize(&m->left);
    Cross(&m->up, (const VEC3 *)&m->at, &m->left);
    m->up.w = 0.0f;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC3 *pos)
{
    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
    m->pos.w = 1.0f;
    m->left.w = 0.0f;
    m->up.w = 0.0f;
    m->at.w = 0.0f;
}

static __inline__ int Succeeded(int result) { return result == 1; }

static __inline__ void SetParent(State *budded, Moby *parent)
{
    budded->transient->data->parent = parent;
}

static __inline__ void SetOffset(State *budded, const VEC3 *from, const VEC3 *to)
{
    Subtract(&budded->transient->data->offset, to, from);
}

Moby *ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(Moby *self, const VEC3 *from, const VEC3 *to, const Navigate *navigate, Moby *controller)
{
    MATRIX4 m;
    Moby *moby;

    m.at.x = to->x - from->x;
    m.at.y = 0.0f;
    m.at.z = to->z - from->z;
    NormalizeOr(&m.at, &m.at, &self->mat.at);
    BuildBasis(&m, &m.at, &G_UpVector);
    SetPosition(&m, from);

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(ARENA_AMOEBOID_SMALL, ARENA_AMOEBOID_SMALL, &m, 0);
    if (moby != 0) {
        Navigate *own = moby->navigate;
        AmoeboidState *state = moby->state;

        own->unk_18 = navigate->unk_18;
        own->unk_14 = navigate->unk_14;
        own->unk_32 = navigate->unk_32;
        own->unk_10 = navigate->unk_10;
        if (!Succeeded(moby->type->init(moby))) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            return 0;
        }
        moby->flags &= ~0x20;
        moby->flags &= ~0x10;
        SetActiveState__12StateMachineP5State(&state->machine, &state->budded);
        SetParent(&state->budded, self);
        state->parent = self;
        state->controller = controller;
        SetOffset(&state->budded, from, to);
        GooSplash_Spawn__FP4MobyPC15GooSplashConfig(moby, &D_L03_002D46A8);
    }
    return moby;
}
