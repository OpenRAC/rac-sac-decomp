/* DestroyMoby__28ExpatState_KnucklesKnockback -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the enemy in its death state and carries the time of the running
 * animation over to the death animation.
 */

typedef struct State {
    char pad_00[0x10];
} State;

typedef struct ExpatData {
    char pad_000[0x1D0];
    State death;                    /* 0x1D0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatState_KnucklesKnockback {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} ExpatState_KnucklesKnockback;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

void DestroyMoby__28ExpatState_KnucklesKnockback(ExpatState_KnucklesKnockback *self)
{
    Moby *moby = self->machine->moby;
    ExpatData *data = moby->data;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    SetActiveState__12StateMachineP5State(self->machine, &data->death);
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 0x16, time);
}
