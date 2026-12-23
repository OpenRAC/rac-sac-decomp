/* GetDesiredState__11ChuuninIdle -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the idle state for the next one when the player enters the trigger that
 * watches over the chuunin.
 */

struct Trigger;

typedef struct ChuuninParams {
    char pad_00[0x10];
    const struct Trigger *defaultTrigger; /* +0x10 */
    char pad_14[0x28];
    const struct Trigger *trigger;    /* +0x3C */
} ChuuninParams;

typedef struct Moby {
    char pad_00[0x54];
    ChuuninParams *params;            /* +0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct ChuuninIdle {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
    char pad_08[8];
    void *nextState;                  /* +0x10 */
} ChuuninIdle;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int targetId;            /* +0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int target, const struct Trigger *trigger);

void *GetDesiredState__11ChuuninIdle(ChuuninIdle *self)
{
    ChuuninParams *params = self->machine->moby->params;
    const struct Trigger *trigger = params->trigger;

    if (trigger == 0)
        trigger = params->defaultTrigger;
    if (ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(g_pActivePlayer->targetId, trigger))
        return self->nextState;
    return self;
}
