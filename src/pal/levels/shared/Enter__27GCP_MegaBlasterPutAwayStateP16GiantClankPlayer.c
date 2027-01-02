/* Enter__27GCP_MegaBlasterPutAwayStateP16GiantClankPlayer -- 168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Entering the mega-blaster put-away state: activates a machine state,
 * sets two fields of the player, starts the animation and loads the movement parameters.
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

typedef struct GiantClankPlayer {
    char pad_000[0x3EC];
    float unk_3EC;                  /* 0x3EC */
    float unk_3F0;                  /* 0x3F0 */
    char pad_3F4[0x77C];
    MoveParams move;                /* 0xB70 */
    char pad_B8C[0x3C];
    StateMachine machine;           /* 0xBC8 */
    char pad_BDC[0xC];
    State state_BE8;                /* 0xBE8 */
} GiantClankPlayer;

extern MoveParams D_L05_002381D8;
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);

void Enter__27GCP_MegaBlasterPutAwayStateP16GiantClankPlayer(void *self, GiantClankPlayer *player)
{
    SetActiveState__12StateMachineP5State(&player->machine, &player->state_BE8);
    player->unk_3EC = 1.0f / 25.0f;
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0xF, 0.0f, 0.15f);
    player->unk_3F0 = 0.2f;
    player->move = D_L05_002381D8;
}
