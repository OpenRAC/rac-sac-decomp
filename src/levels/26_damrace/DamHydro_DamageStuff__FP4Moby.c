/* DamHydro_DamageStuff__FP4Moby -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby caught in the arc between the generator and its obstacle, and
 * shocks the ones that were hurt or killed by it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x20];
    void *unk_20;                   /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct DamHydroParams {
    Moby *obstacle;                 /* 0x00 */
} DamHydroParams;

typedef struct MobyShockedConfig MobyShockedConfig;
struct PLAYER;

extern int G_levelId;
extern const MobyShockedConfig D_L26_00237120;
extern VEC3 *VehicleObstacle_GetRenderPos__FP4Moby(Moby *moby);
extern int MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(
    Moby **found, int maxFound, const VEC3 *center, const VEC3 *extent, int attributes, int unk_5,
    int unk_6);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard,
                                                                            unsigned int level,
                                                                            int replay);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
    Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *direction,
    Moby *source);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
    Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags,
    struct PLAYER *player, int strength, Moby *source, int sound);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void DamHydro_DamageStuff__FP4Moby(Moby *self)
{
    DamHydroParams *params = self->params;
    VEC3 target;

    CopyVector(&target, VehicleObstacle_GetRenderPos__FP4Moby(params->obstacle));
    {
        Moby *found[32] = { 0 };
        float width = self->pos.x - target.x;
        VEC3 extent;
        VEC3 size = { width * 0.5f, 0.8f, 0.2f };
        VEC3 center;
        unsigned int count;
        unsigned int i;

        extent = size;
        center.x = target.x + width * 0.5f;
        center.y = target.y;
        center.z = target.z;
        center.y += self->phase == 1 ? 1.9f : 0.2f;

        count = MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(found, 32, &center, &extent, 0x29, 1,
                                                              0x8002);
        for (i = 0; i < count; i++) {
            Moby *moby = found[i];

            if (!(moby->pos.y > center.y + extent.y) && moby->type->unk_20 != 0) {
                int result = MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
                    moby,
                    ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
                        1, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                    3, 1, &self->pos, &self->up, self);

                if (result == 2 || result == 3)
                    MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
                        moby, &D_L26_00237120, 0.0f, 0, 0, 1, 0, 1);
            }
        }
    }
}
