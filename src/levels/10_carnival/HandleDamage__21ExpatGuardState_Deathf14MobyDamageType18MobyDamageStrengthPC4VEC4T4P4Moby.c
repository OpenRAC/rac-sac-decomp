/* HandleDamage__21ExpatGuardState_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage beyond the guard's health makes its death state active and launches the guard.
 * Returns 3 for a deadly hit and -1 for any other.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    char pad_14[0x14];
} StateMachine;

typedef struct ExpatGuardState_Death {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_Death;

typedef struct GuardData {
    float health;                   /* 0x00 */
    char pad_04[0x24];
    StateMachine machine;           /* 0x28 */
    char pad_50[0x164];
    ExpatGuardState_Death death;    /* 0x1B4 */
} GuardData;

struct Moby {
    char pad_00[0x58];
    GuardData *data;                /* 0x58 */
};

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, ExpatGuardState_Death *state);
extern void StartLaunch__21ExpatGuardState_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(
    ExpatGuardState_Death *self, const VEC4 *pos, const VEC4 *dir, Moby *attacker, int type, int strength);

int HandleDamage__21ExpatGuardState_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    ExpatGuardState_Death *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    GuardData *data = self->machine->moby->data;

    if (data->health < damage) {
        ExpatGuardState_Death *death = &data->death;

        SetActiveState__12StateMachineP5State(&data->machine, death);
        StartLaunch__21ExpatGuardState_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(death, pos, dir, attacker,
                                                                                               type, strength);
        return 3;
    } else {
        return -1;
    }
}
