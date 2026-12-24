/* KudzuArm_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the arm damage helper on the object when there is no attacker or the
 * attacker is of the expected type; returns 2 after the call, 0 otherwise.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_157150.c.
 */

typedef struct {
    char pad00[0x30];
    unsigned int id;           /* 0x30 */
} MobyType;

typedef struct {
    char pad00[0x40];
    MobyType *type;            /* 0x40 */
} Moby;

extern void KudzuArm_Damage__FP4Moby(Moby *moby);

int KudzuArm_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float amount, int type, int strength, const void *unk_vec4, const void *unk_vec5, Moby *attacker) {
    if (attacker == 0 || attacker->type->id == 0x972BED7Du) {
        KudzuArm_Damage__FP4Moby(moby);
        return 2;
    }
    return 0;
}
