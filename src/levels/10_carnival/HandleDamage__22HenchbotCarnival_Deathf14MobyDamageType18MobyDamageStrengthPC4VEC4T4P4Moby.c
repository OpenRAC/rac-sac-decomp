/* HandleDamage__22HenchbotCarnival_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reacts to damage: a deadly hit switches to the death state and launches the
 * henchbot; hits after that are ignored.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct State {
    int unk_00;
    struct StateMachine *machine; /* 0x04 */
} State;

typedef struct StateMachine {
    State *first;      /* 0x00 */
    State *current;    /* 0x04 */
    State *previous;   /* 0x08 */
    void *data;        /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct BotState {
    float health;         /* 0x000 */
    char pad_004[0x54];
    StateMachine machine; /* 0x058 */
    char pad_06C[0x11C];
    State death;          /* 0x188 */
} BotState;

typedef struct Moby {
    char pad_00[0x58];
    BotState *state; /* 0x58 */
} Moby;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartLaunch__22HenchbotCarnival_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(State *self, const VEC4 *pos, const VEC4 *dir, Moby *attacker, int type, int strength);

int HandleDamage__22HenchbotCarnival_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(State *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    BotState *state = self->machine->moby->state;

    if (self->machine->current == self) {
        return 0;
    }
    if (state->health < damage) {
        State *death = &state->death;

        state->health = 0.0f;
        SetActiveState__12StateMachineP5State(&state->machine, death);
        StartLaunch__22HenchbotCarnival_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(death, pos, dir, attacker, type, strength);
        return 3;
    }
    return -1;
}
