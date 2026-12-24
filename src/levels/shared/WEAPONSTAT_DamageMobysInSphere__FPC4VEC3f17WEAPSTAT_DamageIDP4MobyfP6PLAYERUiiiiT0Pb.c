/* WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby in a sphere, except the source and the player's own moby,
 * and gives the player gadget experience for each hit. Returns how many mobys
 * the sphere holds. The damage handler is tested for zero once before the hit and
 * again where it is called, as in the retail code.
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
} VEC4 __attribute__((aligned(16)));

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, int type, int strength, const VEC4 *position, float amount,
                  const VEC4 *direction, Moby *source);     /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC4 up;                        /* 0x20 */
    VEC4 position;                  /* 0x30 */
    MobyType *type;                 /* 0x40 */
};

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

extern DamageInfo g_weaponstats_damageInfo[];

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *center, float radius, int required, int any, int excluded,
    int category);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget,
                                                         Moby *moby, int result);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = 0.0f;
}

/* Gives a vector unit length, or the fallback's value if it is almost zero. */
static __inline__ void NormalizeOr(VEC4 *v, const VEC4 *fallback)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length2 < 9.5367432e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(length2);

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static __inline__ int DamageMoby(Moby *moby, const DamageInfo *info, const VEC3 *position,
                                 const VEC4 *direction, float amount, Moby *source)
{
    VEC4 hitPosition;
    VEC4 hitDirection;

    SetPoint(&hitPosition, position);
    SetPoint(&hitDirection, (const VEC3 *)direction);
    if (moby->type->damage == 0)
        return -1;
    return moby->type->damage(moby, info->type, info->strength, &hitPosition, amount,
                              &hitDirection, source);
}

int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb(
    const VEC3 *center, float radius, int damageId, Moby *source, float amount, PLAYER *player,
    unsigned int gadget, int required, int any, int excluded, const VEC3 *hitPoint,
    unsigned char *killed)
{
    Moby *mobys[16];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        mobys, 16, center, radius, required, any, excluded, 1);
    int i;

    for (i = 0; i < count; i++) {
        Moby *moby = mobys[i];
        const DamageInfo *info = &g_weaponstats_damageInfo[damageId];

        if (moby != source && (player == 0 || moby != player->moby) && moby->type->damage != 0) {
            VEC4 direction;
            VEC3 position;
            int result;

            Sub(&direction, &moby->position, center);
            NormalizeOr(&direction, &moby->up);
            if (hitPoint != 0)
                Copy(&position, hitPoint);
            else
                Copy(&position, center);
            result = DamageMoby(moby, info, &position, &direction, amount, source);
            if (killed != 0)
                *killed = result == 3;
            if (player != 0 && gadget != 0)
                GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, gadget, moby, result);
        }
    }
    return count;
}
