/* PlasmaWhip_Collision__FP4Moby -- 864 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sweeps spheres along the plasma whip's line, damages every moby they touch
 * that this swing has not hit yet, awards gadget experience and sets the
 * victims on fire.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x0 */
    unsigned int word_04;           /* 0x4 */
} SOUND_ASSET_HANDLE;

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct Sphere {
    VEC3 center;                    /* 0x0 */
    float radius;                   /* 0xC */
} Sphere;

typedef struct DamageInfo {
    int mode;                       /* 0x0 */
    float value;                    /* 0x4 */
    int a;                          /* 0x8 */
    int b;                          /* 0xC */
} DamageInfo;

typedef int (*HitFn)(float f, Moby *target, int a, int b, const VEC3 *pos, void *dir, Moby *source);

typedef struct MobyTypeInfo {
    char pad_00[0x60];
    int flammable;                  /* 0x60 */
} MobyTypeInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyTypeInfo *info;             /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct LinePoint {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0xC];
} LinePoint;

typedef struct WhipState {
    PLAYER *player;                 /* 0x000 */
    char pad_004[0x70];
    LinePoint points[18];           /* 0x074 */
    int hitCount;                   /* 0x224 */
    Moby *hits[32];                 /* 0x228 */
} WhipState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    WhipState *state;               /* 0x58 */
};

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char kills;            /* 0x8 */
    char pad_09[3];
    unsigned char timer;            /* 0xC */
} SkillPointTempData;

extern DamageInfo g_weaponstats_damageInfo[];
extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern SOUND_ASSET_HANDLE D_L03_003DA720;
extern MobyFlameConfig D_L03_002D79C8;

extern int MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(
    Moby **found, int max, const Sphere *spheres, int count, int a, int b, int c, int category);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol,
                                                                 float pitch, int b, float dist, unsigned char c, int d);
extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern const MobyFlameEffect *PlasmaWhipShared_GetMobyFlameEffect__Fv(void);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int gadget, PLAYER *player, int strength,
    int b, const MobyFlameEffect *effect, const VEC3 *pos);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int DispatchHit(Moby *target, int index, const VEC3 *pos, void *dir, Moby *source)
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
    return type->hit(f, target, p->a, p->b, pos, dir, source);
}

void PlasmaWhip_Collision__FP4Moby(Moby *self)
{
    WhipState *state;
    Sphere spheres[18];
    Moby *found[20];
    GadgetData *data;
    Moby *moby;
    DamageInfo *flame;
    VEC3 pos;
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
    for (k = 0; k < 18; k += 2) {
        Copy(&spheres[n].center, &state->points[k].pos);
        spheres[n].radius = 0.75f;
        n++;
    }
    count = MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(
        found, 20, spheres, n, 0x69, 1, 0xAE3E, 1);
    data = GADGET_GetData__FUi(7);
    damage = data->level + 0x99;
    flameDamage = data->level + 0xA1;
    for (i = 0; i < count; i++) {
        moby = found[i];
        for (j = 0; j < state->hitCount; j++) {
            if (moby == state->hits[j])
                goto next;
        }
        Copy(&pos, &moby->pos);
        pos.y += 0.4f;
        result = DispatchHit(moby, damage, &self->pos, 0, self);
        GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(state->player, 7, moby, result);
        if (result == 3 && G_levelId == 25) {
            if (g_skillPointTempData.timer > 0 && g_skillPointTempData.timer < 64) {
                g_skillPointTempData.kills++;
                if (g_skillPointTempData.kills >= 40) {
                    HUD_oneLiner__FPCcUi(0, 0x765);
                    GLOBAL_SetFlagBit__FUiUcUc(30, 0xFF, 3);
                    g_skillPointTempData.timer = 64;
                }
            }
        }
        state->hits[state->hitCount] = moby;
        if (state->hitCount == 0)
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA720, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        if (moby->type != 0 && moby->type->info->flammable != 0) {
            flame = &g_weaponstats_damageInfo[flameDamage];
            MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                moby, &D_L03_002D79C8, flame->value, 7,
                MOBY_GetOwner__FPC4Moby(self), flame->b, 1,
                PlasmaWhipShared_GetMobyFlameEffect__Fv(), &pos);
        }
        state->hitCount++;
        if (state->hitCount >= 32)
            break;
next:
        ;
    }
}
