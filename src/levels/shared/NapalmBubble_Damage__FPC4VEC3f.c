/* NapalmBubble_Damage__FPC4VEC3f -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby within range of a napalm bubble on behalf of the player,
 * pushing it along the line to the bubble. As in the original, the hit function is
 * tested a second time before the call, and modes 0, 1 and unknown ones are tested
 * for separately although they give the same damage.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, const VEC3 *pos, const VEC3 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
};

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern DamageInfo g_weaponstats_damageInfo[];
extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max,
    const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Leaves a vector alone whose squared length is below the given limit. */
static __inline__ void Normalize(VEC3 *v, float limit)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < limit) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ int DispatchHit(Moby *target, int index, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *p;
    float damage;

    type = target->type;
    if (type->hit == 0) {
        return -1;
    }
    p = &g_weaponstats_damageInfo[index];
    switch (p->mode) {
    case 0:
    case 1:
        damage = p->value;
        break;
    case 2:
        damage = p->value * 0.5f;
        break;
    default:
        damage = p->value;
        break;
    }
    return type->hit(damage, target, p->a, p->b, pos, dir, source);
}

void NapalmBubble_Damage__FPC4VEC3f(const VEC3 *pos, float range)
{
    Moby *found[32];
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, pos, range,
        0x129, 0x101, 2, 1);
    for (i = 0; i < count; i++) {
        Moby *target = found[i];

        if (target->type != 0 && target->type->hit != 0) {
            VEC3 dir;

            Subtract(&dir, pos, &target->pos);
            Normalize(&dir, 9.5367431640625e-07f);
            DispatchHit(target, 292, &target->pos, &dir, g_pActivePlayer->moby);
        }
    }
}
