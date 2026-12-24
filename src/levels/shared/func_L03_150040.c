/* func_L03_150040 -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby found within a sphere, pushing each one along the
 * direction from it to the centre. The player's moby is the attacker.
 * The last argument is ignored.
 *
 * The retail code tests the hit handler a second time before the dispatch, and
 * it tells damage modes 0 and 1 from the unknown ones although both use the
 * same amount; both redundancies are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef int (*HitFn)(float amount, Moby *target, int a, int b, const VEC3 *pos, const VEC3 *dir, Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                 /* 0x40 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

extern DamageInfo g_weaponstats_damageInfo[];
extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v, float epsilon)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < epsilon) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ int DispatchHit(Moby *target, int index, const VEC3 *pos, const VEC3 *dir, Moby *attacker)
{
    MobyType *type;
    DamageInfo *info;
    float amount;

    type = target->type;
    if (type->hit == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 0:
    case 1:
        amount = info->value;
        break;
    case 2:
        amount = info->value * 0.5f;
        break;
    default:
        amount = info->value;
        break;
    }
    return type->hit(amount, target, info->a, info->b, pos, dir, attacker);
}

void func_L03_150040(const VEC3 *center, float radius, float unused)
{
    Moby *found[32];
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, center, radius, 0x129, 0x101, 2, 1);
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type != 0 && moby->type->hit != 0) {
            VEC3 direction;

            Subtract(&direction, center, &moby->pos);
            Normalize(&direction, 9.5367431640625e-07f);
            DispatchHit(moby, 0x129, &moby->pos, &direction, g_pActivePlayer->moby);
        }
    }
}
