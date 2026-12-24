/* ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the attack data of the moby type with ENEMYSTATS_GetAttackData and
 * damages the target with it. The damage float is taken at offset 0, or at
 * offset 4 in replay mode; the damage type and strength are the fifth and
 * fourth words of the table.
 * Returns the result of the hit.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

/* The global of the module that holds the third argument of the attack
 * data lookup. */
extern unsigned int D_L01_003B166C;

extern void *ENEMYSTATS_GetAttackData__FUiUiUi(unsigned int mobyType,
                                                unsigned int attackType,
                                                unsigned int index);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
    unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(
    unsigned int target, unsigned int mobyType, unsigned int attackType,
    VEC4 *pos, unsigned int extra, Moby *source)
{
    unsigned int *data = (unsigned int *)ENEMYSTATS_GetAttackData__FUiUiUi(
        mobyType, attackType, D_L01_003B166C);
    unsigned int off = GLOBALVARS_IsInReplayMode__Fv() ? 4 : 0;
    unsigned int *slot = (unsigned int *)((char *)data + off);

    return ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
        target, *(float *)slot, data[4], data[3], pos, (VEC4 *)extra, source);
}
