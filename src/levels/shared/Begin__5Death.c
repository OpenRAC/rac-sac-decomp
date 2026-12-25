/* Begin__5Death -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death animation and puts the weapon state machine into its state
 * without a weapon.
 */

typedef struct Moby Moby;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0xADC];
    StateMachine weaponStates;      /* 0xD40 */
    State noWeapon;                 /* 0xD54 */
} PLAYER;

typedef struct PlayerStates {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} PlayerStates;

typedef struct Death {
    int unk_00;
    PlayerStates *machine;          /* 0x04 */
} Death;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

void Begin__5Death(Death *self)
{
    PLAYER *player = self->machine->player;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.15f, 0, 1, 0.0f);
    SetActiveState__12StateMachineP5State(&player->weaponStates, &player->noWeapon);
}
