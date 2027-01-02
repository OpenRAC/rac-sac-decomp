/* PlasmaWhipWave_Collision__FP4Moby -- 788 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Finds the mobys touched by the points of a plasma whip wave, damages each
 * one once, awards gadget experience and sets flammable targets on fire.
 * Adapted from rac-sac-decomp src/levels/shared/ElectroBall_ShockMoby__FP4MobyT0.c.
 */

typedef struct Moby Moby;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Sphere {
    Vec3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef int (*HitFn)(float f, Moby *target, int a, int b, void *pos, void *dir, Moby *self);

typedef struct MobyInfo {
    char pad_00[0x60];
    int flammable;                  /* 0x60 */
} MobyInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyInfo *info;                 /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

typedef struct HitList {
    Moby *mobys[32];                /* 0x00 */
} HitList;

typedef struct WaveState {
    char pad_00[0x64];
    Vec3 points[10];                /* 0x64 */
    int hitCount;                   /* 0xDC */
    HitList hits;                   /* 0xE0 */
} WaveState;

struct Moby {
    char pad_00[0x30];
    Vec3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    WaveState *state;               /* 0x58 */
};

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct SkillPointData {
    char pad_00[8];
    unsigned char count;            /* 0x08 */
    char pad_09[3];
    unsigned char timer;            /* 0x0C */
} SkillPointData;

extern DamageInfo g_weaponstats_damageInfo[];
extern void *g_pActivePlayer;
extern int G_levelId;
extern SkillPointData g_skillPointTempData;
extern char D_L03_002D7BE8[];

extern int MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(Moby **found, int max, const Sphere *spheres, int count, int a, int b, int c, int category);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(void *player, int a, Moby *moby, int result);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void *MOBY_GetOwner__FPC4Moby(Moby *moby);
extern int PlasmaWhipShared_GetMobyFlameEffect__Fv(void);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const void *config, float damage, unsigned int gadget, void *player, int strength, int b, int effect, const Vec3 *pos);

static __inline__ void CopyVec3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void CopyXZ(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->z = src->z;
}

static __inline__ int DispatchHit(Moby *target, int index, void *pos, void *dir, Moby *self)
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
    return type->hit(f, target, p->a, p->b, pos, dir, self);
}

void PlasmaWhipWave_Collision__FP4Moby(Moby *self)
{
    WaveState *state;
    Sphere spheres[10];
    Moby *found[20];
    GadgetData *data;
    Moby *target;
    HitList *hits;
    DamageInfo *flame;
    Vec3 pos;
    int damage;
    int flameDamage;
    int count;
    int result;
    int i;
    int j;
    int k;
    int n;

    state = self->state;
    if (state->hitCount >= 32)
        return;
    n = 0;
    for (k = 0; k < 10; k++) {
        CopyVec3(&spheres[n].pos, &state->points[k]);
        spheres[n].radius = 0.75f;
        n++;
    }
    count = MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(found, 20, spheres, n, 0x69, 1, 0xAE3E, 1);
    data = GADGET_GetData__FUi(7);
    damage = data->level + 0xA6;
    flameDamage = data->level + 0xA1;
    for (i = 0; i < count; i++) {
        target = found[i];
        hits = &state->hits;
        for (j = 0; j < state->hitCount; j++) {
            if (target == hits->mobys[j])
                goto next;
        }
        result = DispatchHit(target, damage, &self->pos, 0, self);
        GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(g_pActivePlayer, 7, target, result);
        if (result == 3 && G_levelId == 0x19) {
            SkillPointData *skill = &g_skillPointTempData;

            if (skill->timer != 0 && skill->timer < 0x40) {
                skill->count++;
                if (skill->count >= 40) {
                    HUD_oneLiner__FPCcUi(0, 0x765);
                    GLOBAL_SetFlagBit__FUiUcUc(0x1E, 0xFF, 3);
                    skill->timer = 0x40;
                }
            }
        }
        hits->mobys[state->hitCount] = target;
        if (target->type != 0 && target->type->info->flammable != 0) {
            CopyXZ(&pos, &self->pos);
            pos.y = self->pos.y;
            flame = &g_weaponstats_damageInfo[flameDamage];
            MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(target, D_L03_002D7BE8, flame->value, 7, MOBY_GetOwner__FPC4Moby(self), flame->b, 1, PlasmaWhipShared_GetMobyFlameEffect__Fv(), &pos);
        }
        state->hitCount++;
        if (state->hitCount >= 32)
            break;
    next:
        ;
    }
}
