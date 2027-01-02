/* Enter__13GCP_HurtStateP16GiantClankPlayer -- 148 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Entering the hurt state sets its motion parameters, changes the active state
 * of the state machine, starts the hurt animation and sets the player's hurt timer.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct MotionParams {
    float speedMin;     /* 0x00 */
    float speedMax;     /* 0x04 */
    float moveRate;     /* 0x08 */
    float moveDecay;    /* 0x0C */
    float turnLimit;    /* 0x10 */
    float turnRate;     /* 0x14 */
    float turnDecay;    /* 0x18 */
} MotionParams;

typedef struct GiantClankPlayer {
    char pad_000[0xAE0];
    float hurtTimer;        /* 0xAE0 */
    char pad_AE4[0x8C];
    MotionParams motion;    /* 0xB70 */
    char pad_B8C[0x3C];
    StateMachine machine;   /* 0xBC8 */
    State state_BDC;        /* 0xBDC */
} GiantClankPlayer;

typedef struct GCP_HurtState GCP_HurtState;

extern MotionParams D_L05_00238340;
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);

void Enter__13GCP_HurtStateP16GiantClankPlayer(GCP_HurtState *self, GiantClankPlayer *player)
{
    player->motion = D_L05_00238340;
    SetActiveState__12StateMachineP5State(&player->machine, &player->state_BDC);
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 10, 0.0f, 0.15f);
    player->hurtTimer = 50.0f;
}
