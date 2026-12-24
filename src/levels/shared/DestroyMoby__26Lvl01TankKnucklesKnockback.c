/* DestroyMoby__26Lvl01TankKnucklesKnockback -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the tank in its death state while keeping the time of the animation that
 * is playing.
 */

typedef struct State {
    char pad_00[0x4];
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct TankContent {
    char pad_000[0x194];
    State death;                    /* 0x194 */
} TankContent;

typedef struct Moby {
    char pad_00[0x58];
    TankContent *state;             /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void DestroyMoby__26Lvl01TankKnucklesKnockback(State *self)
{
    Moby *moby = self->machine->moby;
    TankContent *content = moby->state;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    SetActiveState__12StateMachineP5State(self->machine, &content->death);
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 3, time);
}
