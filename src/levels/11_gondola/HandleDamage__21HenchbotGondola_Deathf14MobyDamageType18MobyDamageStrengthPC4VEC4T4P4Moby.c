/* HandleDamage__21HenchbotGondola_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets damage that exceeds the health of the enemy start its death: the state
 * becomes active and the enemy is launched.  Other damage is left to other states.
 */

struct VEC4;
struct Moby;

typedef struct State {
    int field_00;
    struct StateMachine *machine;           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x4];
    State *active;                          /* 0x04 */
    char pad_08[0x8];
    struct Moby *moby;                      /* 0x10 */
} StateMachine;

typedef struct EnemyData {
    float health;                           /* 0x000 */
    char pad_004[0x28];
    StateMachine machine;                   /* 0x02C */
    char pad_040[0x1E4];
    State death;                            /* 0x224 */
} EnemyData;

typedef struct Moby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
} Moby;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartLaunch__21HenchbotGondola_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(State *self, const struct VEC4 *pos, const struct VEC4 *dir, Moby *attacker, int type, int strength);

int HandleDamage__21HenchbotGondola_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(State *self, float damage, int type, int strength, const struct VEC4 *pos, const struct VEC4 *dir, Moby *attacker)
{
    EnemyData *data = self->machine->moby->data;

    if (self->machine->active == self)
        return 0;
    if (data->health < damage) {
        data->health = 0.0f;
        SetActiveState__12StateMachineP5State(&data->machine, &data->death);
        StartLaunch__21HenchbotGondola_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(&data->death, pos, dir, attacker, type, strength);
        return 3;
    } else {
        return -1;
    }
}
