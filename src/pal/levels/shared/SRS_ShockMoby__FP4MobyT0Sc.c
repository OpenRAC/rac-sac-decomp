/* SRS_ShockMoby__FP4MobyT0Sc -- 772 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Links a shock bolt from the shot (or from one of its bolts) to a target, damages the
 * target and awards experience; upgraded shots pass the shock on to one more target nearby.
 * Returns whether the hit killed the target.
 * The hit handler is tested a second time before it is called, and damage modes 0 and 1 have
 * the same body as the default; the retail code performs the test and holds the body twice.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ElectroBall_ShockMoby__FP4MobyT0.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef int (*HitFn)(float damage, Moby *target, int id, int flags, VEC3 *pos, void *dir, Moby *source);

typedef struct MobyDef {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyDef;

typedef struct MobyType {
    char pad_00[0x10];
    MobyDef *def;                           /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                              /* 0x20 */
    char pad_24[0x27];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct ShockBolt {
    char pad_00[0x48];
    VEC3 pos;                               /* 0x48 */
} ShockBolt;

typedef struct DamageInfo {
    int mode;                               /* 0x00 */
    float value;                            /* 0x04 */
    int id;                                 /* 0x08 */
    int flags;                              /* 0x0C */
} DamageInfo;

typedef struct ShockShot {
    char pad_00[0xC];
    int slot[3];                            /* 0x0C */
    char pad_18[0x1C];
    unsigned short level;                   /* 0x34 */
    unsigned short spawnsBall;              /* 0x36 */
    char pad_38[0x10];
    float damageBonus;                      /* 0x48 */
} ShockShot;

struct Moby {
    char pad_00[0x20];
    float dir[4];                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    ShockShot *shot;                        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern DamageInfo g_weaponstats_damageInfo[];
extern float D_L03_002D8464;
extern const float D_L03_002D8438[];
extern int ShockBoltData_IsShocking__FP4Moby(Moby *moby);
extern ShockBolt *ShockBoltData_GetPointer__FUi(unsigned int slot);
extern int ShockBoltData_ShockMoby__FPC4VEC3P4Moby(const VEC3 *from, Moby *moby);
extern void ElectroBall_Spawn__FP4Mobyff17WEAPSTAT_DamageIDfP6PLAYER(Moby *moby, float a, float b, int damageId, float c, PLAYER *player);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);

int SRS_ShockMoby__FP4MobyT0Sc(Moby *self, Moby *target, signed char from)
{
    Moby *found[2];
    ShockShot *shot;
    PLAYER *player;
    int free;
    int i;
    const VEC3 *start;
    int result;

    if (target == 0) {
        return 0;
    }
    if (target->type->hit == 0) {
        return 0;
    }
    if (!(target->type->def->flags & 2) && (target->flags & 6)) {
        return 0;
    }
    if (ShockBoltData_IsShocking__FP4Moby(target)) {
        return 0;
    }
    shot = self->shot;
    player = g_pActivePlayer;
    free = -1;
    for (i = 0; i < 3; i++) {
        if (ShockBoltData_GetPointer__FUi(shot->slot[i]) == 0) {
            free = i;
            break;
        }
    }
    if (free >= 0) {
        start = &self->pos;
        if (from >= 0) {
            ShockBolt *bolt = ShockBoltData_GetPointer__FUi(shot->slot[from]);

            if (bolt == 0) {
                return 0;
            }
            start = &bolt->pos;
        }
        shot->slot[free] = ShockBoltData_ShockMoby__FPC4VEC3P4Moby(start, target);
        if (shot->spawnsBall && target->type->category == 1) {
            int damageId = shot->level + 0x29;

            ElectroBall_Spawn__FP4Mobyff17WEAPSTAT_DamageIDfP6PLAYER(target, 75.0f, D_L03_002D8464, damageId, 3.0f, player);
        }
        result = -1;
        if (target->type->hit != 0) {
            int index = shot->level + 0x19;
            const DamageInfo *info = &g_weaponstats_damageInfo[index];
            float base;
            float damage;
            int id;

            switch (info->mode) {
            case 0:
            case 1:
                base = info->value;
                break;
            case 2:
                base = info->value * 0.5f;
                break;
            default:
                base = info->value;
                break;
            }
            damage = shot->damageBonus * base + base;
            id = GADGET_IsModInstalled__FUiUi(5, 0xB) ? 0x13 : info->id;
            result = target->type->hit(damage, target, id, info->flags, &self->pos, self->dir, self);
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 5, target, result);
        }
        if (from < 0 && shot->level >= 3) {
            ShockBolt *bolt = ShockBoltData_GetPointer__FUi(shot->slot[free]);

            if (bolt != 0) {
                unsigned int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 2, &bolt->pos, D_L03_002D8438[shot->level], 0x169, 0x101, 2, 1);
                unsigned int n;

                for (n = 0; n < count; n++) {
                    if (found[n] != target && found[n] != player->moby && found[n]->type->hit != 0) {
                        SRS_ShockMoby__FP4MobyT0Sc(self, found[n], -1);
                        break;
                    }
                }
            }
        }
        return result == 3;
    }
    return 0;
}
