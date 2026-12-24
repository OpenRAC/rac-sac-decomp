/* Update__13HenchbotStuckf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the navigator work the henchbot free; once it is, the state to return to
 * is requested.
 */

typedef struct Moby Moby;
typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct StateData {
    void *nextState;                        /* 0x00 */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                        /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotStuck {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    void *returnState;                      /* 0x0C */
    Navigate *navigate;                     /* 0x10 */
    NavigateParams *navigateParams;         /* 0x14 */
} HenchbotStuck;

extern float D_L04_002CF6DC;
extern int Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsf(Navigate *navigate, Moby *moby, const NavigateParams *params, float facing);

void Update__13HenchbotStuckf(HenchbotStuck *self, float dt)
{
    StateData *data = self->machine->data;

    if (Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsf(self->navigate, self->machine->moby, self->navigateParams, D_L04_002CF6DC))
        data->nextState = self->returnState;
}
