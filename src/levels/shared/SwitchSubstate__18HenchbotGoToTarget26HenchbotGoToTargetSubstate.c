/* SwitchSubstate__18HenchbotGoToTarget26HenchbotGoToTargetSubstate -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the gait of the walking state: clears the navigation's motion when
 * running starts or ends, blends to the animation and sets the gait.
 */

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[0x8];
    float unk_08;                       /* 0x08 */
    float unk_0C;                       /* 0x0C */
    char pad_10[0xC];
    float unk_1C;                       /* 0x1C */
    float unk_20;                       /* 0x20 */
    float unk_24;                       /* 0x24 */
} Navigate;

typedef struct GoToTargetConfig {
    int walkGait;                       /* 0x00 */
    int runGait;                        /* 0x04 */
} GoToTargetConfig;

typedef struct GoToTargetData {
    char pad_00[0x8];
    int substate;                       /* 0x08 */
} GoToTargetData;

typedef struct StateMachine {
    char pad_00[0xC];
    GoToTargetData *data;               /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct HenchbotGoToTarget {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x4];
    int gait;                           /* 0x0C */
    Navigate *navigate;                 /* 0x10 */
    char pad_14[0x14];
    const GoToTargetConfig *config;     /* 0x28 */
} HenchbotGoToTarget;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a3, int a4, float start);

static __inline__ void ClearMotion(Navigate *navigate)
{
    navigate->unk_1C = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    navigate->unk_08 = 0.0f;
    navigate->unk_0C = 0.0f;
}

static __inline__ int IsInSubstate(const GoToTargetData *data, int substate)
{
    return data->substate == substate;
}

void SwitchSubstate__18HenchbotGoToTarget26HenchbotGoToTargetSubstate(HenchbotGoToTarget *self, int substate)
{
    Moby *moby = self->machine->moby;
    GoToTargetData *data = self->machine->data;

    if (substate == 1 || data->substate == 1) {
        ClearMotion(self->navigate);
    }
    switch (substate) {
    case 0:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.15f, 0, 1, 0.0f);
        self->gait = self->config->runGait;
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.15f, 0, 1, 0.0f);
        self->gait = self->config->walkGait;
        break;
    case 3:
        if (!IsInSubstate(data, 3)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.15f, 0, 1, 0.0f);
        }
        break;
    }
    data->substate = substate;
}
