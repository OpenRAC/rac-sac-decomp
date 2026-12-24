/* OnPlayerLeave__10GBP_Repair -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Player leaves the gadget-bot repair: clears the repair flag, stops and
 * frees the four electric-data slots, then resets the state machine to its
 * default desired state.
 *
 * Adapted from rac-sac-decomp src/levels/shared/End__15GadgetBotRepair.c.
 */

struct Electric_Data;
struct StateMachine;

extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);
extern void GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct GBPRepairState {
    char pad_000[0x24];
    char machine[0x204 - 0x24]; /* 0x024: the state machine */
    int flag204;                /* 0x204 */
};

struct GBPRepairOwner {
    char pad_00[0x58];
    struct GBPRepairState *state; /* 0x58 */
};

struct GBPRepairSlots {
    char pad_00[0x04];
    struct Electric_Data *slot[4]; /* 0x04 */
};

struct GBPRepairCtx {
    char pad_00[0x0C];
    struct GBPRepairSlots *slots; /* 0x0C */
    struct GBPRepairOwner *owner; /* 0x10 */
};

struct GadgetBotRepairPlayer {
    char pad_00[0x04];
    struct GBPRepairCtx *ctx;   /* 0x04 */
};

void OnPlayerLeave__10GBP_Repair(struct GadgetBotRepairPlayer *self)
{
    unsigned int i;
    struct Electric_Data **p;
    struct GBPRepairState *state;
    struct GBPRepairCtx *ctx = self->ctx;

    i = 0;
    state = ctx->owner->state;
    p = &ctx->slots->slot[0];
    state->flag204 = 0;

    do {
        if (*p != 0) {
            Electric_Stop__FP13Electric_Data(*p);
            Electric_FreePooledData__FP13Electric_Data(*p);
            *p = 0;
        }
        i++;
        p++;
    } while (i < 4);

    GetDesiredStateDefault__12StateMachine((struct StateMachine *)state->machine);
}
