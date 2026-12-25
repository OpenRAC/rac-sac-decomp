/* Enter__19GCP_SpinAttackStateP16GiantClankPlayer -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Entering the spin attack: activates a machine state, starts the
 * animation and resets the number of hits dealt.
 */

typedef struct State {
    int unk_00[3];
} State;

typedef struct StateMachine {
    State *first;       /* 0x00 */
    State *current;     /* 0x04 */
    int unk_08[3];
} StateMachine;

typedef struct GiantClankPlayer {
    char pad_000[0xBC8];
    StateMachine machine;           /* 0xBC8 */
    State state_BDC;                /* 0xBDC */
} GiantClankPlayer;

typedef struct SpinAttackState {
    int unk_00;
    unsigned char hits;     /* 0x04 */
} SpinAttackState;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);

void Enter__19GCP_SpinAttackStateP16GiantClankPlayer(SpinAttackState *self, GiantClankPlayer *player)
{
    SetActiveState__12StateMachineP5State(&player->machine, &player->state_BDC);
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x1D, 0.0f, 0.15f);
    self->hits = 0;
}
