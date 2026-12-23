/* CLANK_MissionFailed__FP5CLANKP4Mobyi -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts Clank in a mission failed state unless he is in one already; a stealth
 * takedown in progress handles the failure itself.
 */

typedef struct Moby Moby;
typedef struct State State;

typedef struct StateVtbl {
    char pad_00[0x50];
    short typeDelta;                        /* 0x50 */
    short typeIndex;                        /* 0x52 */
    int (*GetType)(State *self);            /* 0x54 */
} StateVtbl;

struct State {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    const StateVtbl *vtbl;                  /* 0x08 */
};

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct CLANK {
    char pad_000[0x264];
    unsigned int abilities;                 /* 0x264 */
    char pad_268[0x84C];
    StateMachine states;                    /* 0xAB4 */
    char pad_ABC[0x18C];
    State missionFail;                      /* 0xC48 */
    State missionFailFall;                  /* 0xC54 */
} CLANK;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MissionFailed__15StealthTakeDownP4Mobyi(State *self, Moby *moby, int reason);
extern void SetFailData__15MissionFailFallP4Mobyi(State *self, Moby *moby, int reason);
extern void SetFailData__11MissionFailP4Mobyifb(State *self, Moby *moby, int reason, float delay, unsigned char instant);

void CLANK_MissionFailed__FP5CLANKP4Mobyi(CLANK *self, Moby *moby, int reason)
{
    State *state = self->states.current;

    if (state == &self->missionFail || state == &self->missionFailFall) {
        return;
    }
    if (state != 0 && state->vtbl->GetType((State *)((char *)state + state->vtbl->typeDelta)) == 0x259FB3) {
        MissionFailed__15StealthTakeDownP4Mobyi(state, moby, reason);
    } else if (!(self->abilities & 2)) {
        SetActiveState__12StateMachineP5State(&self->states, &self->missionFailFall);
        SetFailData__15MissionFailFallP4Mobyi(&self->missionFailFall, moby, reason);
    } else {
        SetActiveState__12StateMachineP5State(&self->states, &self->missionFail);
        SetFailData__11MissionFailP4Mobyifb(&self->missionFail, moby, reason, 0.0f, 0);
    }
}
