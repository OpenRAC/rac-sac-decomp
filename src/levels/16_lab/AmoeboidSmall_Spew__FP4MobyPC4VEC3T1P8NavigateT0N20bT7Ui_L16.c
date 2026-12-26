/* AmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0N20bT7Ui -- 1096 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a small amoeboid that is spat out by its parent: places it upright at
 * the given position, hands it the navigation settings of the parent, starts
 * its spewed state and emits a burst of streaks. Returns the new moby or 0.
 *
 * As in the retail code, the normalized direction to the target is stored in
 * the forward axis and then overwritten by the parent's forward axis, and the
 * fourth components of the three axes are written twice.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;
typedef struct State State;
typedef struct StateMachine { char pad_00[0xB0]; } StateMachine;
typedef struct AmoeboidSmall_Spewed {
    char pad_00[0xDC];
    Moby *source;                   /* 0xDC */
} AmoeboidSmall_Spewed;

typedef struct Navigate {
    char pad_00[0x10];
    void *trigger;                  /* 0x10 */
    int unk_14;                     /* 0x14 */
    Moby *moby;                     /* 0x18 */
    char pad_1C[0x16];
    unsigned char canFall;          /* 0x32 */
    char pad_33[9];
    Moby *unk_3C;                   /* 0x3C */
    Moby *unk_40;                   /* 0x40 */
    unsigned char unk_44;           /* 0x44 */
    unsigned char unk_45;           /* 0x45 */
    char pad_46[2];
    Moby *unk_48;                   /* 0x48 */
    char pad_4C[8];
    unsigned int unk_54;            /* 0x54 */
} Navigate;

typedef struct AmoeboidSmallData {
    char pad_00[0x57];
    unsigned char unk_57;           /* 0x57 */
    unsigned char unk_58;           /* 0x58 */
    char pad_59[0x43];
    StateMachine states;            /* 0x9C */
    AmoeboidSmall_Spewed spewed;    /* 0x14C */
} AmoeboidSmallData;

typedef struct MobyType {
    char pad_00[0x14];
    int (*init)(Moby *moby);        /* 0x14 */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    Navigate *navigate;             /* 0x54 */
    AmoeboidSmallData *data;        /* 0x58 */
};

typedef struct STREAK_Config STREAK_Config;
typedef struct STREAK_ConeEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const STREAK_Config *config;    /* 0x24 */
} STREAK_ConeEmitter;

extern const VEC3 G_UpVector;
extern const STREAK_Config D_L16_002B7260;
extern const STREAK_Config D_L16_002B7230;
extern int D_L16_00275C60;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char mode);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void SetParent__20AmoeboidSmall_SpewedP4Moby(AmoeboidSmall_Spewed *state, Moby *parent);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int count, float age, float step);

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (square < 9.53674316e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(square);
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

static __inline__ void NormalizeSafe(VEC4 *out, const VEC4 *in, const VEC4 *fallback)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float inverse;

    if (square < 9.53674316e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        inverse = 1.0f / sqrtf(square);
        out->x = inverse * in->x;
        out->y = inverse * in->y;
        out->z = inverse * in->z;
    }
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyAxis(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    CopyVec4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ int IsFalse(int value)
{
    return value != 1;
}

Moby *AmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0N20bT7Ui(Moby *self, const VEC3 *pos, const VEC3 *target, Navigate *navigate, Moby *a4, Moby *a5, Moby *a6, int a7, unsigned char a8, unsigned int a9)
{
    MATRIX4 m;
    Moby *moby;

    m.forward.x = target->x - pos->x;
    m.forward.y = 0.0f;
    m.forward.z = target->z - pos->z;
    NormalizeSafe(&m.forward, &m.forward, &self->matrix.forward);
    BuildBasis(&m, &self->matrix.forward, &G_UpVector);
    Copy3(&m.pos, pos);
    SetAffine(&m);

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFD30C5D1, 0xFD30C5D1, &m, 0);
    if (moby != 0) {
        Navigate *own = moby->navigate;
        AmoeboidSmallData *data = moby->data;
        STREAK_ConeEmitter emitter;

        own->moby = navigate->moby;
        own->unk_14 = navigate->unk_14;
        own->canFall = navigate->canFall;
        own->trigger = navigate->trigger;
        own->unk_3C = a5;
        own->unk_40 = a4;
        own->unk_48 = a6;
        own->unk_44 = a7;
        own->unk_45 = a8;
        own->unk_54 = a9;
        if (IsFalse(moby->type->init(moby))) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            return 0;
        }
        data->unk_57 = 0;
        data->unk_58 = 1;
        SetActiveState__12StateMachineP5State(&data->states, (State *)&data->spewed);
        SetParent__20AmoeboidSmall_SpewedP4Moby(&data->spewed, self);
        data->spewed.source = self;

        SetVec3(&emitter.center, pos->x, pos->y, pos->z);
        emitter.radius0 = 0.0f;
        emitter.radius1 = 0.0f;
        CopyAxis(&emitter.axis, &moby->matrix.forward);
        emitter.minCosine = 0.9f;
        if (own->unk_45) {
            emitter.config = &D_L16_002B7260;
        } else {
            emitter.config = &D_L16_002B7230;
        }
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L16_00275C60, &emitter, 15, 0.0f, 0.0f);
    }
    return moby;
}
