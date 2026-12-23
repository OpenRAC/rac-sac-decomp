/* HandleDamage__30Doppleganger_DisguisedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage as every take-down state does and checks the skill point with
 * the result; nothing happens once the doppleganger is revealed.
 */

typedef struct VEC4 VEC4;

typedef struct DamageInfo {
    int type;                               /* 0x0 */
} DamageInfo;

typedef struct DopplegangerVars {
    unsigned char pad_00[0x3D];
    unsigned char revealed;                 /* 0x3D */
} DopplegangerVars;

typedef struct Moby {
    unsigned char pad_00[0x58];
    DopplegangerVars *vars;                 /* 0x58 */
} Moby;

typedef struct Enemy {
    unsigned char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} Enemy;

typedef struct TakeDownState {
    unsigned char pad_00[0x04];
    Enemy *enemy;                           /* 0x04 */
} TakeDownState;

extern DamageInfo HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(TakeDownState *self, float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact, Moby *source);
extern void Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(Moby *moby, DamageInfo info);

DamageInfo HandleDamage__30Doppleganger_DisguisedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(TakeDownState *self, float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    Moby *moby = self->enemy->moby;
    DamageInfo none = {-1};

    if (moby->vars->revealed == 0) {
        DamageInfo info = HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(self, damage, type, strength, direction, impact, source);

        Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(moby, info);
        return info;
    }
    return none;
}
