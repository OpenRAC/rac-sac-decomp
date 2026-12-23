/* HandleDamage__29Doppleganger_RevealedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the common take-down handle the damage once the doppleganger is
 * revealed, and checks the skill point; ignores the damage before.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed;               /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;               /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct Doppleganger_RevealedTakeDown {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} Doppleganger_RevealedTakeDown;

extern int HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(void *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source);
extern void Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(Moby *moby, int info);

int HandleDamage__29Doppleganger_RevealedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(Doppleganger_RevealedTakeDown *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    Moby *moby = self->machine->moby;

    if (moby->state->revealed) {
        int info = HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(self, damage, type, strength, position, direction, source);

        Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(moby, info);
        return info;
    }
    return -1;
}
