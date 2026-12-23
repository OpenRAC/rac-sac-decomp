/* WeaponPickup_CleanupPickup__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the pickup scene: restores the animation callback of the player, shows or
 * puts away the weapon and gives control back.
 */

struct Moby;

typedef struct WeaponPickupState {
    char pad_00[0x80];
    void (*savedPostAnim)(struct Moby *moby);   /* 0x80 */
    char pad_84[0x88 - 0x84];
    struct Moby *weapon;        /* 0x88 */
} WeaponPickupState;

typedef struct AnimData {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);        /* 0xB0 */
} AnimData;

typedef struct Moby {
    char pad_00[0x48];
    AnimData *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    WeaponPickupState *state;   /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    int unk_70;                 /* 0x70 */
} Moby;

extern unsigned int D_L01_0026CB8C;

struct State;

typedef struct GadgetState {
    char pad_00[0x44];
    int current;                /* 0x44 */
} GadgetState;

/* The two player classes use the same place for their state. */
typedef union PlayerStates {
    struct StateMachine *machine;       /* Clank: start of the state machine */
    short ratchet[2];                   /* Ratchet: the second one is the state to enter */
} PlayerStates;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x574 - 0x264];
    GadgetState *gadgets;       /* 0x574 */
    char pad_578[0xAB4 - 0x578];
    PlayerStates states;        /* 0xAB4 */
    char pad_AB8[0x11F0 - 0xAB8];
    unsigned int unk_11F0;      /* 0x11F0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void SetActiveState__12StateMachineP5State(void *machine, struct State *state);
extern void WEAPON_ShowWeapon__FP6PLAYERb(PLAYER *player, int show);
extern void WEAPON_Disarm__FP6PLAYER(PLAYER *player);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CAMERA_PopSystemUpdate__F14CameraSystemID(int camera);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void LevelMusic_Fade__FUib(unsigned int channel, int stop);

void WeaponPickup_CleanupPickup__FP4Moby(Moby *moby)
{
    PLAYER *player = g_pActivePlayer;
    WeaponPickupState *state = moby->state;

    player->moby->anim->postAnim = state->savedPostAnim;
    if (player->gadgets->current == 1) {
        SetActiveState__12StateMachineP5State(&player->states, 0);
        player->unk_11F0 |= 2;
        WEAPON_ShowWeapon__FP6PLAYERb(player, 1);
    } else if (player->gadgets->current == 0) {
        player->states.ratchet[1] = 0;
        WEAPON_Disarm__FP6PLAYER(player);
    }
    CONTROLLER_SetActiveContext__FUi(2);
    CAMERA_PopSystemUpdate__F14CameraSystemID(0);
    MOBY_SetEnemyCanUpdate__Fb(1);
    D_L01_0026CB8C = 0;
    LevelMusic_Fade__FUib(0, 1);
}
