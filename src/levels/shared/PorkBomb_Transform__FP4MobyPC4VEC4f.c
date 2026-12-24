/* PorkBomb_Transform__FP4MobyPC4VEC4f -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits every moby around an exploded pork bomb that it has not hit yet and that can
 * be transformed, and gives the player experience for it. The retail code tests for
 * the damage modes 0 and 1 although they take the same value as the default.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, const VEC4 *pos, const VEC4 *direction, Moby *source);

typedef struct MobyTypeInfo {
    char pad_00[0x10];
    int transformable;              /* 0x10 */
} MobyTypeInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyTypeInfo *info;             /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct PorkBombState {
    char pad_00[0x50];
    unsigned int level;             /* 0x50 */
    Moby *hits[32];                 /* 0x54 */
    unsigned int hitCount;          /* 0xD4 */
} PorkBombState;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    PorkBombState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern DamageInfo g_weaponstats_damageInfo[];
extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC4 *center, float radius, int required, int any, int excluded, int category);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);

/* Tells whether the bomb has hit a moby before. */
static __inline__ int HasHit(const PorkBombState *state, const Moby *moby)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < state->hitCount; i++) {
        if (state->hits[i] == moby) {
            found = 1;
            break;
        }
    }
    return found;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = 0.0f;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* Makes v a unit vector; returns 0 when it is too short. */
static __inline__ unsigned char Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 9.5367432e-07f) {
        return 0;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ int DispatchHit(Moby *target, int index, const VEC4 *pos, const VEC4 *direction, Moby *source)
{
    MobyType *type;
    DamageInfo *p;
    float f;

    type = target->type;
    if (type->hit == 0)
        return -1;
    p = &g_weaponstats_damageInfo[index];
    switch (p->mode) {
    case 0:
    case 1:
        f = p->value;
        break;
    case 2:
        f = p->value * 0.5f;
        break;
    default:
        f = p->value;
        break;
    }
    return type->hit(f, target, p->a, p->b, pos, direction, source);
}

void PorkBomb_Transform__FP4MobyPC4VEC4f(Moby *self, const VEC4 *pos, float radius)
{
    PorkBombState *state = self->state;
    Moby *found[16];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, pos, radius, 0x129, 0x101, 2, 1);
    int i;

    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (!HasHit(state, moby)) {
            state->hits[state->hitCount++] = moby;
            if ((moby->flags & 0xF) == 1 && moby->type->info->transformable != 0) {
                VEC4 direction;
                int result;

                Sub(&direction, &moby->pos, pos);
                if (!Normalize(&direction)) {
                    Negate(&direction, &moby->forward);
                }
                result = DispatchHit(moby, state->level + 0x71, pos, &direction, self);
                GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(g_pActivePlayer, 8, moby, result);
            }
        }
    }
}
