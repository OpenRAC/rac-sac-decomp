/* End__15GadgetBotRepair -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the gadget-bot repair: clears the repair flag on the owner's state,
 * then stops and frees the four electric-data slots, clearing each one that
 * is set.
 *
 * Adapted from rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_1DC000.c.
 */

struct Electric_Data;

struct GBRepairState {
    char pad_000[0x204];
    int flag204;                /* 0x204 */
};

struct GBRepairOwner {
    char pad_00[0x58];
    struct GBRepairState *state; /* 0x58 */
};

struct GBRepairSlots {
    char pad_00[0x04];
    struct Electric_Data *slot[4]; /* 0x04 */
};

struct GBRepairCtx {
    char pad_00[0x0C];
    struct GBRepairSlots *slots; /* 0x0C */
    struct GBRepairOwner *owner; /* 0x10 */
};

struct GadgetBotRepair {
    char pad_00[0x04];
    struct GBRepairCtx *ctx;    /* 0x04 */
};

extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);

void End__15GadgetBotRepair(struct GadgetBotRepair *self)
{
    struct GBRepairCtx *ctx = self->ctx;
    struct Electric_Data **slot;
    unsigned int i;

    i = 0;
    slot = &ctx->slots->slot[0];
    ctx->owner->state->flag204 = 0;

    do {
        if (*slot != 0) {
            Electric_Stop__FP13Electric_Data(*slot);
            Electric_FreePooledData__FP13Electric_Data(*slot);
            *slot = 0;
        }
        i++;
        slot++;
    } while (i < 4);
}
