/* AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7 -- 1076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a small amoeboid off its parent: creates it facing the way it is
 * thrown, hands it the parent's navigation and starts its budded state.
 * Returns the new moby, or 0 when it cannot be created.
 * The forward axis is copied onto itself, with a w that is not set yet, and
 * the w of the left and up axes is cleared twice: the retail code performs
 * these copies and stores too.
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

typedef struct AmoeboidSmallParams {
    Navigate navigate;      /* 0x00 */
    char pad_34[8];
    struct Moby *unk_3C;    /* 0x3C */
    struct Moby *unk_40;    /* 0x40 */
    unsigned char unk_44;   /* 0x44 */
    unsigned char burning;  /* 0x45 */
    char pad_46[2];
    struct Moby *unk_48;    /* 0x48 */
    char pad_4C[8];
    unsigned int unk_54;    /* 0x54 */
} AmoeboidSmallParams;

typedef struct BuddedData {
    struct Moby *parent;    /* 0x00 */
    VEC3 offset;            /* 0x04 */
    unsigned char unk_10;   /* 0x10 */
} BuddedData;

typedef struct TransientData {
    char pad_00[0xC];
    BuddedData *data;       /* 0x0C */
} TransientData;

typedef struct State {
    int unk_00;
    TransientData *transient; /* 0x04 */
} State;

typedef struct StateMachine { int unk_00; } StateMachine;

typedef struct AmoeboidSmallState {
    char pad_00[0x57];
    unsigned char unk_57;   /* 0x57 */
    unsigned char unk_58;   /* 0x58 */
    char pad_59[0x43];
    StateMachine machine;   /* 0x9C */
    char pad_A0[0xB8];
    State budded;           /* 0x158 */
    char pad_160[0xC8];
    struct Moby *parent;    /* 0x228 */
} AmoeboidSmallState;

typedef struct Moby {
    MATRIX4 mat;
    MobyType *type;         /* 0x40 */
    char pad_44[0x10];
    AmoeboidSmallParams *params; /* 0x54 */
    AmoeboidSmallState *state;   /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const GooSplashConfig D_L16_002B73E0;
extern const GooSplashConfig D_L16_002B73C8;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GooSplash_Spawn__FP4MobyPC15GooSplashConfig(Moby *moby, const GooSplashConfig *config);

#define AMOEBOID_SMALL 0xFD30C5D1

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

static __inline__ void SetOffset(State *budded, const VEC3 *from, const VEC3 *to, unsigned char flag)
{
    BuddedData *data = budded->transient->data;

    Subtract(&data->offset, to, from);
    data->unk_10 = flag;
}

Moby *AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(Moby *self, const VEC3 *from, const VEC3 *to, const Navigate *navigate,
                                                               Moby *a4, Moby *a5, Moby *a6, int a7, unsigned char burning,
                                                               unsigned int a9, unsigned char a10)
{
    MATRIX4 m;
    Moby *moby;

    m.at.x = to->x - from->x;
    m.at.y = 0.0f;
    m.at.z = to->z - from->z;
    NormalizeOr(&m.at, &m.at, &self->mat.at);
    BuildBasis(&m, &m.at, &G_UpVector);
    SetPosition(&m, from);

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(AMOEBOID_SMALL, AMOEBOID_SMALL, &m, 0);
    if (moby != 0) {
        AmoeboidSmallParams *params = moby->params;
        AmoeboidSmallState *state = moby->state;

        params->navigate.unk_18 = navigate->unk_18;
        params->navigate.unk_14 = navigate->unk_14;
        params->navigate.unk_32 = navigate->unk_32;
        params->navigate.unk_10 = navigate->unk_10;
        params->unk_3C = a5;
        params->unk_40 = a4;
        params->unk_48 = a6;
        params->unk_44 = a7;
        params->burning = burning;
        params->unk_54 = a9;
        if (!Succeeded(moby->type->init(moby))) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            return 0;
        }
        state->unk_57 = 0;
        state->unk_58 = 1;
        SetActiveState__12StateMachineP5State(&state->machine, &state->budded);
        SetParent(&state->budded, self);
        state->parent = self;
        SetOffset(&state->budded, from, to, a10);
        if (params->burning) {
            GooSplash_Spawn__FP4MobyPC15GooSplashConfig(moby, &D_L16_002B73E0);
        } else {
            GooSplash_Spawn__FP4MobyPC15GooSplashConfig(moby, &D_L16_002B73C8);
        }
    }
    return moby;
}
