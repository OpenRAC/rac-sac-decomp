/* Update__23KingpinState_Suspiciousf -- 464 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the kingpin's suspicious state: chains his animations, then counts each
 * substate down and hands over once no guards are left on duty.
 */

typedef struct Moby Moby;

struct StateMachine;
struct State;

typedef struct KingpinData {
    char pad_00[0x20];
    unsigned int anim;              /* 0x20 */
    char pad_24[0x78];
    unsigned char unk_9C;           /* 0x9C */
    char pad_9D[0x4B];
    char machine[0x24];             /* 0xE8 */
    char nextState[4];              /* 0x10C */
} KingpinData;

struct Moby {
    char pad_00[0x58];
    KingpinData *data;              /* 0x58 */
};

typedef struct KingpinSuspiciousCounters {
    unsigned int ticks;             /* 0x00 */
    unsigned int substate;          /* 0x04 */
} KingpinSuspiciousCounters;

typedef struct KingpinSuspiciousMachine {
    char pad_00[0xC];
    KingpinSuspiciousCounters *counters;    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} KingpinSuspiciousMachine;

typedef struct KingpinSuspiciousState {
    char pad_00[4];
    KingpinSuspiciousMachine *machine;      /* 0x04 */
} KingpinSuspiciousState;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void ChangeSubstate__23KingpinState_SuspiciousUi(KingpinSuspiciousState *state, unsigned int substate);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern int Kingpin_AreNoGuardsDeployed__FP4Moby(Moby *moby);

static __inline__ void PlayAnim(Moby *moby, KingpinData *data, unsigned int anim)
{
    data->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.1f, 0, 1, 0.0f);
}

void Update__23KingpinState_Suspiciousf(KingpinSuspiciousState *self, float dt)
{
    KingpinSuspiciousMachine *machine = self->machine;
    Moby *moby = machine->moby;
    KingpinSuspiciousCounters *counters = machine->counters;
    KingpinData *data = moby->data;

    if (data->anim == 8 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        PlayAnim(moby, data, 1);
    else if (data->anim == 1 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        PlayAnim(moby, data, 9);
    data->unk_9C = 1;

    switch (counters->substate) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            PlayAnim(moby, data, 9);
        if (++counters->ticks > 100)
            ChangeSubstate__23KingpinState_SuspiciousUi(self, 2);
        break;
    case 2:
        if (++counters->ticks > 100)
            ChangeSubstate__23KingpinState_SuspiciousUi(self, 3);
        break;
    case 3:
        if (Kingpin_AreNoGuardsDeployed__FP4Moby(moby))
            SetActiveState__12StateMachineP5State((struct StateMachine *)data->machine,
                                                  (struct State *)data->nextState);
        break;
    }
}
