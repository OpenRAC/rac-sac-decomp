/* Begin__8Disguise -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the disguise: switches the controller to the disguise context and puts
 * the weapon state machine into its state without a weapon.
 */

typedef struct DisguiseData {
    char pad_00[4];
    int substate;                   /* 0x04 */
    char pad_08[4];
    unsigned int savedContext;      /* 0x0C */
} DisguiseData;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x268];
    unsigned int flags;             /* 0x268 */
    char pad_26C[0xAD4];
    StateMachine weaponStates;      /* 0xD40 */
    State noWeapon;                 /* 0xD54 */
    char pad_D68[0x488];
    int field_11F0;                 /* 0x11F0 */
} PLAYER;

typedef struct PlayerStates {
    char pad_00[0xC];
    DisguiseData *data;             /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} PlayerStates;

typedef struct Disguise {
    int unk_00;
    PlayerStates *machine;          /* 0x04 */
    char pad_08[0xC];
} Disguise;

extern struct { PLAYER *player; } g_pActivePlayer;
extern unsigned int CONTROLLER_GetActiveContext__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void ResetWeapon(PLAYER *player)
{
    SetActiveState__12StateMachineP5State(&player->weaponStates, &player->noWeapon);
    player->field_11F0 &= ~2;
}

void Begin__8Disguise(Disguise *self)
{
    DisguiseData *data = self->machine->data;

    data->substate = 0;
    data->savedContext = CONTROLLER_GetActiveContext__Fv();
    CONTROLLER_SetActiveContext__FUi(0x40);
    g_pActivePlayer.player->flags |= 2;
    ResetWeapon(g_pActivePlayer.player);
}
