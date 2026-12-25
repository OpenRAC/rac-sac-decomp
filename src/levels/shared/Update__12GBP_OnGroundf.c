/* Update__12GBP_OnGroundf -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the bot with the player's input and keeps its run animation in step.
 */

typedef struct Moby Moby;
typedef struct SpringParams SpringParams;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

typedef struct PlayerControl {
    char pad_00[0x30];
    float speed;                /* 0x30 */
} PlayerControl;

extern const SpringParams D_L04_002CCC00;
extern PlayerControl D_L04_003D2638;

extern void GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams(Moby *moby, int can_move, const SpringParams *params);
extern void GadgetBot_UpdatePlayerMovement__FP4Mobyf(Moby *moby, float maxDrop);
extern void GadgetBot_UpdateRunAnim__FP4Mobyff(Moby *moby, float speed, float minSpeed);

void Update__12GBP_OnGroundf(State *self, float dt)
{
    Moby *moby = self->machine->moby;

    GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams(moby, 1, &D_L04_002CCC00);
    GadgetBot_UpdatePlayerMovement__FP4Mobyf(moby, 1.5f);
    GadgetBot_UpdateRunAnim__FP4Mobyff(moby, D_L04_003D2638.speed, 0.01f);
}
