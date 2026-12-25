/* Enter__27GCP_MegaBlasterPullOutStateP16GiantClankPlayer -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Entering the mega-blaster pull-out state: activates a machine
 * state, starts the animation, updates the weapon twice with no elapsed time,
 * unfolds the blaster and loads the movement parameters.
 */

typedef struct MoveParams {
    int w[7];
} MoveParams;

typedef struct State {
    int unk_00[3];
} State;

typedef struct StateMachine {
    State *first;       /* 0x00 */
    State *current;     /* 0x04 */
    int unk_08[3];
} StateMachine;

typedef struct Moby Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x3B4];
    Moby *blaster;                  /* 0x3B4 */
    char pad_3B8[0x735];
    unsigned char unk_AED;          /* 0xAED */
    char pad_AEE[0x82];
    MoveParams move;                /* 0xB70 */
    char pad_B8C[0x3C];
    StateMachine machine;           /* 0xBC8 */
    char pad_BDC[0x3C];
    State state_C18;                /* 0xC18 */
} GiantClankPlayer;

extern MoveParams D_L05_002381D8;
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern void WEAPON_Update__FP6PLAYERf(GiantClankPlayer *player, float dt);
extern void GiantQwarkBlaster_MegaBlasterExpand__FP4Moby(Moby *blaster);

void Enter__27GCP_MegaBlasterPullOutStateP16GiantClankPlayer(void *self, GiantClankPlayer *player)
{
    SetActiveState__12StateMachineP5State(&player->machine, &player->state_C18);
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x18, 0.0f, 0.15f);
    player->unk_AED = 1;
    WEAPON_Update__FP6PLAYERf(player, 0.0f);
    WEAPON_Update__FP6PLAYERf(player, 0.0f);
    GiantQwarkBlaster_MegaBlasterExpand__FP4Moby(player->blaster);
    player->move = D_L05_002381D8;
}
