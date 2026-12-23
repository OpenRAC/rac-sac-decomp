/* PirateMelee_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the pirate through its state machine. A hit by a moby of category 13
 * first sets a skill point counter that is between 1 and 63 to 128.
 */

struct VEC4;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct EnemyStateMachine {
    int field_00;
} EnemyStateMachine;

typedef struct PirateState {
    char pad_00[0x3C];
    EnemyStateMachine machine;              /* 0x3C */
} PirateState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    PirateState *state;                     /* 0x58 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char field_0C;                 /* 0x0C */
    char pad_0D[3];
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(EnemyStateMachine *machine, float damage, int type, int strength, const struct VEC4 *direction, const struct VEC4 *impact, Moby *source);

int PirateMelee_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type, int strength, const struct VEC4 *direction, const struct VEC4 *impact, Moby *source)
{
    PirateState *state = moby->state;

    if (source != 0 && source->type->category == 13) {
        if (g_skillPointTempData.field_0C > 0 && g_skillPointTempData.field_0C < 0x40) {
            g_skillPointTempData.field_0C = 0x80;
        }
    }
    return HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&state->machine, damage, type, strength, direction, impact, source);
}
