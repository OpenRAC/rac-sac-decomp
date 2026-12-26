/* HandleDamage__15OperaAlienDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the death state when the damage uses up the health of the alien,
 * runs the optional callback of the config and reports the kill. Returns 0
 * when already dying, 3 on a kill and -1 otherwise.
 */

struct VEC4;

typedef struct Moby {
    char pad_00[0x58];
    float *state;                       /* 0x58, starts with the health */
} Moby;

typedef struct StateMachine {
    char pad_00[0x04];
    struct OperaAlienDeath *current;    /* 0x04 */
    char pad_08[0x08];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct OperaAlienDeathConfig {
    char pad_00[0x1C];
    void (*on_kill)(Moby *moby);        /* 0x1C */
} OperaAlienDeathConfig;

typedef struct OperaAlienDeath {
    char pad_00[0x04];
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x04];
    OperaAlienDeathConfig *config;      /* 0x0C */
} OperaAlienDeath;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, OperaAlienDeath *state);
extern void OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(Moby *moby, int type, Moby *source);

/* The bool result of a method. */
typedef struct Bool {
    unsigned char value;
} Bool;

/* Damage of type 10 kills without the callback. */
static __inline__ Bool ShouldCall(OperaAlienDeath *self, int type)
{
    Bool result;
    int wantsCallback = type != 10;

    result.value = wantsCallback && self->config->on_kill != 0;
    return result;
}

int HandleDamage__15OperaAlienDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    OperaAlienDeath *self, float damage, int type, int strength,
    const struct VEC4 *direction, const struct VEC4 *impact, Moby *source)
{
    float *health = self->machine->moby->state;

    if (self->machine->current == self)
        return 0;
    if (*health - damage > 0.0f)
        return -1;
    SetActiveState__12StateMachineP5State(self->machine, self);
    if (ShouldCall(self, type).value)
        self->config->on_kill(self->machine->moby);
    OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(self->machine->moby, type, source);
    return 3;
}
