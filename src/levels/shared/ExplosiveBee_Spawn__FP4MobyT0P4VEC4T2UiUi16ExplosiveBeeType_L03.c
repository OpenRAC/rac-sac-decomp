/* ExplosiveBee_Spawn__FP4MobyT0P4VEC4T2UiUi16ExplosiveBeeType -- 1536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an exploding bee of a given kind at a position, looking in a direction. Its look depends on the kind and,
 * for the ordinary one, on the level of the weapon; a bee of kind 5 counts as level 3 at least. The bee starts small,
 * without a target, and flies first to a point in front of its source.
 *
 * Kinds 1 and 3 have the same look but are tested apart, as in the retail code. The retail code also asks for the
 * owner of the source without using the answer, and copies the w component of the position before it sets it to 1.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    int unk_00;
    int unk_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct TargetEntity {
    int kind;                       /* 0x00: -1 none, 0 a moby, 1 a bolt */
    Moby *moby;                     /* 0x04 */
    VEC3 point;                     /* 0x08 */
} TargetEntity;

typedef struct BeeState {
    VEC3 point;                     /* 0x00 */
    VEC3 offset;                    /* 0x0C */
    TargetEntity target;            /* 0x18 */
    VEC3 stinger;                   /* 0x2C */
    unsigned int index;             /* 0x38 */
    Moby *swarm;                    /* 0x3C */
    char pad_40[0x8];
    float alpha;                    /* 0x48 */
    float speed;                    /* 0x4C */
    float hoverTime;                /* 0x50 */
    char pad_54[0x4];
    unsigned int level;             /* 0x58 */
    float scale;                    /* 0x5C */
    unsigned int attacks;           /* 0x60 */
    int sound;                      /* 0x64 */
    char pad_68[0x38];
    int unk_A0;                     /* 0xA0 */
    char pad_A4[0xC];
    int type;                       /* 0xB0 */
    unsigned char drawTail;         /* 0xB4 */
    unsigned char poisonous;        /* 0xB5 */
    char pad_B6[0x2];
    float blend;                    /* 0xB8 */
} BeeState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BeeState *state;                /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    unsigned int color;             /* 0x68 */
    char pad_6C[0x4];
    float timer;                    /* 0x70 */
};

extern const VEC3 G_UpVector;
extern const VEC3 G_ZeroVector;
extern const SOUND_ASSET_HANDLE D_L03_003D8858;

extern float sqrtf(float x);
extern void *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char flags);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float range, unsigned char channel, int flag);
extern void ExplosiveBee_ScaleBee__FP4Mobyf(Moby *moby, float scale);
extern void ExplosiveBee_AutoUpdateStingerColor__FP4Moby(Moby *moby);

/* A new bee is small and grows later. */
#define START_SCALE 0.1f

#define V3(v) ((VEC3 *)&(v))

/* The larger of two values, by reference. */
static __inline__ const unsigned int *Max(const unsigned int *a, const unsigned int *b)
{
    return *b < *a ? a : b;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *forward, const VEC3 *up)
{
    Cross(V3(m->right), up, forward);
    m->right.w = 0.0f;
    Normalize(V3(m->right));
    Cross(V3(m->up), V3(m->forward), V3(m->right));
    m->up.w = 0.0f;
}

/* Makes an upright matrix from a forward axis and a position. */
static __inline__ void BuildMatrix(MATRIX4 *m, const VEC3 *forward, const VEC4 *pos)
{
    Copy(V3(m->forward), forward);
    Cross(V3(m->right), &G_UpVector, forward);
    Cross(V3(m->up), forward, V3(m->right));
    Copy4(&m->pos, pos);
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

Moby *ExplosiveBee_Spawn__FP4MobyT0P4VEC4T2UiUi16ExplosiveBeeType(Moby *source, Moby *swarm, const VEC4 *pos, const VEC4 *direction,
    unsigned int index, unsigned int level, int type)
{
    unsigned int look;
    VEC3 forward;
    MATRIX4 matrix;
    VEC3 start;
    VEC3 point;
    Moby *bee;
    BeeState *state;

    MOBY_GetOwner__FPC4Moby(source);
    if (type == 5) {
        unsigned int least = 3;

        level = *Max(&least, &level);
    }
    look = 0xB932F1EF;
    if (type == 1) {
        look = 0x0526E41E;
    } else if (type == 2) {
        look = 0x76B62069;
    } else if (type == 3) {
        look = 0x0526E41E;
    } else if (type == 4) {
        look = 0xC1A8DE38;
    } else if (level >= 3) {
        look = 0x7E9CC249;
    }
    Copy(&forward, V3(*direction));
    BuildMatrix(&matrix, &forward, pos);
    bee = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xB932F1EF, look, &matrix, 0);
    if (bee == 0) {
        return 0;
    }
    Copy(&start, V3(matrix.pos));
    start.y = matrix.pos.y + 0.25f - 0.8f * START_SCALE;
    Scale(&point, V3(source->matrix.forward), 3.0f);
    Add(&point, &point, V3(source->matrix.pos));
    Copy(V3(bee->matrix.pos), &start);
    Copy(V3(bee->matrix.forward), &forward);
    Normalize(V3(bee->matrix.forward));
    BuildBasis(&bee->matrix, V3(bee->matrix.forward), &G_UpVector);
    ExplosiveBee_ScaleBee__FP4Mobyf(bee, START_SCALE);
    state = bee->state;
    Copy(&state->point, &point);
    Copy(&state->stinger, &G_ZeroVector);
    Copy(&state->offset, &G_ZeroVector);
    state->swarm = swarm;
    state->index = index;
    state->level = level;
    state->scale = START_SCALE;
    state->hoverTime = 0.0f;
    state->attacks = 0;
    state->drawTail = 0;
    state->poisonous = 0;
    state->blend = 0.0f;
    state->speed = 0.3f;
    state->alpha = 255.0f;
    ExplosiveBee_AutoUpdateStingerColor__FP4Moby(bee);
    state->type = type;
    state->target.kind = -1;
    state->unk_A0 = 0;
    bee->timer = 0.0f;
    bee->mode = 0;
    bee->flags |= 0x40;
    switch (type) {
    case 1:
        bee->color = 0xFFFF3322;
        break;
    case 0:
    case 2:
    case 5:
        bee->color = 0xFFFFFFFF;
        break;
    case 3:
        bee->color = 0xFFFFFFFF;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(bee, &D_L03_003D8858, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    }
    bee->flags |= 0x4400;
    return bee;
}
