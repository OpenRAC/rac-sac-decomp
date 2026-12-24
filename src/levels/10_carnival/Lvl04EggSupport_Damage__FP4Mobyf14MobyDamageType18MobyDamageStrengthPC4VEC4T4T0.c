/* Lvl04EggSupport_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets one type of attacker blow the egg support up, which makes the building on
 * it fall.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    void *params;                   /* 0x54 */
} Moby;

typedef struct EggSupportParams {
    Moby *building;                 /* 0x00 */
} EggSupportParams;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void Lvl04EggSupport_Asplode__FP4Moby(Moby *self);
extern void Lvl04EggBuilding_Fall__FP4Moby(Moby *building);

int Lvl04EggSupport_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction,
    Moby *attacker)
{
    if (attacker->type->id == 0xA36B73B4) {
        EggSupportParams *params = self->params;

        Lvl04EggSupport_Asplode__FP4Moby(self);
        Lvl04EggBuilding_Fall__FP4Moby(params->building);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
    return 0;
}
