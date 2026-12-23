/* ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a moby with an enemy's attack, using the statistics of the current
 * level. Returns -1 when the moby cannot be hit.
 */

struct VEC3;

typedef struct MobyType {
    char pad_00[0x20];
    void *hit;                  /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
} Moby;

typedef struct EnemyStats_Attack {
    float damage[2];            /* 0x00: normal, replay */
    char pad_08[4];
    int strength;               /* 0x0C */
    int type;                   /* 0x10 */
} EnemyStats_Attack;

extern int G_levelId;
extern const EnemyStats_Attack *ENEMYSTATS_GetAttackData__FUiUiUi(unsigned int enemy, unsigned int attack,
                                                                  unsigned int level);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
    Moby *moby, float damage, int type, int strength, const struct VEC3 *direction, const struct VEC3 *impact,
    Moby *source);

int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int enemy, unsigned int attackId,
                                                 struct VEC3 *impact, struct VEC3 *direction, Moby *source)
{
    const EnemyStats_Attack *attack = ENEMYSTATS_GetAttackData__FUiUiUi(enemy, attackId, G_levelId);

    if (moby->type->hit != 0) {
        return MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
            moby, attack->damage[GLOBALVARS_IsInReplayMode__Fv() ? 1 : 0], attack->type, attack->strength,
            direction, impact, source);
    }
    return -1;
}
