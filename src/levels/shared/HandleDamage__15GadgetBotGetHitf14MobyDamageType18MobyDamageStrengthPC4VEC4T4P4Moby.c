/* HandleDamage__15GadgetBotGetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a gadgebot that is already reacting to a hit. The first three seconds
 * are ignored; a hit it survives restarts the reaction.
 */

typedef struct GadgetBotData {
    char pad_00[0x210];
    float health;                   /* 0x210 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotData *state;           /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotGetHit {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    float time;                     /* 0x0C */
} GadgetBotGetHit;

extern int GadgetBot_IsDead__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, GadgetBotGetHit *state);

int HandleDamage__15GadgetBotGetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    GadgetBotGetHit *self, float damage, int type, int strength, const void *pos,
    const void *direction, Moby *attacker)
{
    Moby *moby = self->machine->moby;
    GadgetBotData *data = moby->state;
    float health;

    if (self->time < 3.0f)
        return 0;
    if (GadgetBot_IsDead__FP4Moby(moby))
        return -1;
    health = data->health - damage;
    if (!(health <= 0.01f)) {
        data->health = health;
        SetActiveState__12StateMachineP5State(self->machine, self);
        return 2;
    }
    return -1;
}
