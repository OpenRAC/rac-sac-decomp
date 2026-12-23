/* Walloper_ShockEnemies__FP4MobyPC4VEC3P6PLAYERPQ215WalloperContent7HitData -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shocks the enemies around a point that the punch itself did not hit, with a
 * bolt for each of the first three.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x20];
    void *hit;                  /* 0x20 */
} MobyType;

typedef struct WalloperState {
    char pad_00[0xE8];
    int boltCount;              /* 0xE8 */
    int bolts[3];               /* 0xEC */
} WalloperState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x58 - 0x44];
    WalloperState *state;       /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct HitData {
    Moby *mobys[16];            /* 0x00 */
    int count;                  /* 0x40 */
} HitData;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                  /* 0x5C */
} GadgetData;

typedef struct DamageInfo {
    int unk_00;                 /* 0x00 */
    float damage;               /* 0x04 */
    int unk_08;                 /* 0x08 */
    int strength;               /* 0x0C */
} DamageInfo;

typedef struct MobyShockedConfig MobyShockedConfig;

extern float D_L03_002D8558[];
extern const char D_L03_00296730[];
extern DamageInfo g_weaponstats_damageInfo[];
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int ShockBoltData_ShockMoby__FPC4VEC3P4Moby(const VEC3 *pos, Moby *moby);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags, PLAYER *player, int strength, Moby *source, int sound);

void Walloper_ShockEnemies__FP4MobyPC4VEC3P6PLAYERPQ215WalloperContent7HitData(Moby *moby, const VEC3 *pos, PLAYER *player, HitData *hits)
{
    Moby *found[16];
    WalloperState *state = moby->state;
    int level = GADGET_GetData__FUi(6)->level;
    int damage = level + 105;
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, pos, D_L03_002D8558[level], 0x129, 0x101, 2, 1);
    for (i = 0; i < count; i++) {
        Moby *enemy = found[i];
        int j;

        if (enemy == moby || enemy == player->moby || enemy->type->hit == 0) {
            continue;
        }
        for (j = 0; j < hits->count; j++) {
            if (enemy == hits->mobys[j]) {
                goto next;
            }
        }
        if ((enemy->flags & 0xF) == 1 && state->boltCount < 3) {
            const DamageInfo *info = &g_weaponstats_damageInfo[damage];

            state->bolts[state->boltCount] = ShockBoltData_ShockMoby__FPC4VEC3P4Moby(pos, enemy);
            state->boltCount++;
            MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(enemy, (const MobyShockedConfig *)D_L03_00296730, info->damage, 6, player, info->strength, 0, 1);
        }
next:
        ;
    }
}
