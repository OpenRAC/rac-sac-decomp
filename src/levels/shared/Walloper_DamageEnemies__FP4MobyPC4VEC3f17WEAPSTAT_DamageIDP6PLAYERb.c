/* Walloper_DamageEnemies__FP4MobyPC4VEC3f17WEAPSTAT_DamageIDP6PLAYERb -- 1052 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every enemy around a point that the current punch or shockwave has not hit
 * yet, pushes it away from that point, and sets it on fire. The first enemy hit by a
 * punch uses up one round of the gadget.
 *
 * As in the original code, damage modes 0 and 1 are tested although they give the
 * same value as the default, and the damage handler of an enemy is tested a second
 * time before it is called. The result of giving the experience is not used.
 * The w component of the push direction is stored but never read.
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
    VEC4 row[4];
} MATRIX4;

struct Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *self, float damage, int type, int strength, const VEC4 *pos,
        const VEC4 *dir, struct Moby *source);  /* 0x20 */
} MobyType;

typedef struct HitData {
    struct Moby *mobys[16];     /* 0x00 */
    int count;                  /* 0x40 */
} HitData;

typedef struct WalloperState {
    char pad_00[0x4C];
    HitData hits[2];            /* 0x4C */
} WalloperState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    MobyType *type;             /* 0x40 */
    char pad_44[0x58 - 0x44];
    WalloperState *state;       /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;         /* 0x5C */
    int ammo;                   /* 0x60 */
} GadgetData;

typedef struct DamageInfo {
    int mode;                   /* 0x00 */
    float value;                /* 0x04 */
    int type;                   /* 0x08 */
    int strength;               /* 0x0C */
} DamageInfo;

typedef struct WalloperBurnConfig WalloperBurnConfig;

extern float D_L03_003DACE0;
extern const char D_L03_002D85B8[];
extern DamageInfo g_weaponstats_damageInfo[];
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void Walloper_ShockEnemies__FP4MobyPC4VEC3P6PLAYERPQ215WalloperContent7HitData(Moby *moby, const VEC3 *pos, PLAYER *player, HitData *hits);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalized);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern void WalloperBurn_Spawn__FP4MobyPC18WalloperBurnConfig(Moby *moby, const WalloperBurnConfig *config);

static __inline__ const VEC3 *AsVec3(const VEC4 *v)
{
    return (const VEC3 *)v;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetVec4(VEC4 *out, const VEC3 *v, float w)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = w;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Normalizes a vector; returns 0 when it is too short for that. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        float length = sqrtf(lengthSquared);

        Scale(v, 1.0f / length, v);
        return 1;
    }
    return 0;
}

static __inline__ int DamageMoby(Moby *target, int id, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    MobyType *type = target->type;
    const DamageInfo *info;
    float damage;

    if (type->damage == 0) {
        return -1;
    }
    info = &g_weaponstats_damageInfo[id];
    switch (info->mode) {
    case 0:
    case 1:
        damage = info->value;
        break;
    case 2:
        damage = info->value * 0.5f;
        break;
    default:
        damage = info->value;
        break;
    }
    return type->damage(target, damage, info->type, info->strength, pos, dir, source);
}

static __inline__ int HitMoby(Moby *target, int id, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    VEC4 hitPos;
    VEC4 hitDir;

    SetVec4(&hitPos, pos, 1.0f);
    SetVec4(&hitDir, dir, 0.0f);
    return DamageMoby(target, id, &hitPos, &hitDir, source);
}

void Walloper_DamageEnemies__FP4MobyPC4VEC3f17WEAPSTAT_DamageIDP6PLAYERb(Moby *self, const VEC3 *pos, float radius, int damageId, PLAYER *player, int isShockwave)
{
    Moby *found[16];
    VEC4 aim;
    unsigned int level;
    int hitIndex;
    HitData *hits;
    int count;
    int i;

    hitIndex = isShockwave ? 1 : 0;
    level = GADGET_GetData__FUi(6)->level;
    hits = &self->state->hits[hitIndex];
    if (hits->count >= 16) {
        return;
    }
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, pos, radius, 0x129, 0x101, 0x36, 1);
    CopyVec4(&aim, &PLAYER_GetAimMatrix__FP6PLAYER(player)->row[2]);
    for (i = 0; i < count; i++) {
        Moby *enemy = found[i];
        VEC4 dir;
        int j;

        if (enemy == self || enemy == player->moby || enemy->type->damage == 0) {
            continue;
        }
        for (j = 0; j < hits->count; j++) {
            if (enemy == hits->mobys[j]) {
                goto next;
            }
        }
        if (level >= 3 && !isShockwave) {
            Walloper_ShockEnemies__FP4MobyPC4VEC3P6PLAYERPQ215WalloperContent7HitData(self, pos, player, hits);
        }
        if (hits->count == 0 && hitIndex == 0) {
            GadgetData *data = GADGET_GetData__FUi(6);

            if (data->ammo != 0) {
                data->ammo--;
            }
        }
        hits->mobys[hits->count] = enemy;
        hits->count++;
        dir.x = enemy->pos.x - pos->x;
        dir.z = enemy->pos.z - pos->z;
        dir.y = 0.0f;
        dir.w = 0.0f;
        if (Normalize((VEC3 *)&dir)) {
            if (!isShockwave) {
                if (VEC_AngleBetweenVectors__FPC4VEC3T0b(AsVec3(&dir), AsVec3(&aim), 0) > D_L03_003DACE0) {
                    VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&dir, &aim, &dir, D_L03_003DACE0);
                }
            }
        } else {
            CopyVec4(&dir, &aim);
        }
        GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 6, enemy, HitMoby(enemy, damageId, &self->pos, AsVec3(&dir), self));
        WalloperBurn_Spawn__FP4MobyPC18WalloperBurnConfig(enemy, (const WalloperBurnConfig *)D_L03_002D85B8);
next:
        ;
    }
}
