/* Update__15BoltThief_Deathf -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the death animation has ended, explodes the thief and either prepares its
 * next fall into combat, starts its respawn, or destroys it.
 */

typedef struct State State;

typedef struct BoltThiefParams {
    char pad_00[0x54];
    int respawns;               /* 0x54 */
    char pad_58[0x24];
    unsigned char fallsIntoCombat; /* 0x7C */
} BoltThiefParams;

typedef struct BoltThiefState {
    char pad_000[0x20C];
    char fallIntoCombat[0xEC];  /* 0x20C */
    char respawn[4];            /* 0x2F8 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x54];
    BoltThiefParams *params;    /* 0x54 */
    BoltThiefState *state;      /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_Death {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_Death;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void BoltThief_Explode__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void BoltThief_Destroy__FP4MobybT1(Moby *moby, int a, int b);

void Update__15BoltThief_Deathf(BoltThief_Death *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        BoltThiefParams *params = moby->params;

        BoltThief_Explode__FP4Moby(moby);
        if (params->fallsIntoCombat) {
            SetActiveState__12StateMachineP5State(self->machine, (State *)moby->state->fallIntoCombat);
        } else if (params->respawns) {
            SetActiveState__12StateMachineP5State(self->machine, (State *)moby->state->respawn);
        } else {
            BoltThief_Destroy__FP4MobybT1(moby, 0, 1);
        }
    }
}
