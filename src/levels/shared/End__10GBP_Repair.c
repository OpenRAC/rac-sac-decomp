/* End__10GBP_Repair -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the repair: clears the repair flag on the owner's state, stops and
 * frees the four electric-data slots (clearing each one that is set), then
 * stops the repair's positional sound if its handle is still valid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/End__15GadgetBotRepair.c.
 */

struct Electric_Data;

extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);

struct GBP_RepairState {
    char pad_000[0x204];
    int flag204;                /* 0x204 */
};

struct GBP_RepairOwner {
    char pad_00[0x58];
    struct GBP_RepairState *state; /* 0x58 */
};

struct GBP_RepairSlots {
    char pad_00[0x04];
    struct Electric_Data *slot[4]; /* 0x04 */
    char pad_14[0x34 - 0x14];
    unsigned int soundHandle;   /* 0x34 */
};

struct GBP_RepairCtx {
    char pad_00[0x0C];
    struct GBP_RepairSlots *slots; /* 0x0C */
    struct GBP_RepairOwner *owner; /* 0x10 */
};

struct GBP_Repair {
    char pad_00[0x04];
    struct GBP_RepairCtx *ctx;  /* 0x04 */
};

void End__10GBP_Repair(struct GBP_Repair *self)
{
    struct GBP_RepairCtx *ctx = self->ctx;
    struct GBP_RepairSlots *slots;
    struct Electric_Data **slot;
    unsigned int i;

    i = 0;
    slots = ctx->slots;
    slot = &slots->slot[0];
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

    if (SOUND_IsHandleValid__FUi(slots->soundHandle)) {
        SOUND_StopPositionalSound__FUib(slots->soundHandle, 0);
    }
}
