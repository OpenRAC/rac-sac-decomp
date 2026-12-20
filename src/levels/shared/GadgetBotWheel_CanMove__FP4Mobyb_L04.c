/* GadgetBotWheel_CanMove__FP4Mobyb -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the wheel's movement callback whether the gadget bot may move, using
 * the callback's context argument; with no callback installed the wheel may move.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VOLMEM_FreeMemSize__Fv.c.
 */

struct GadgetBotWheelMoby;

typedef int (*GadgetBotWheelCanMoveFunc)(void *context);

struct GadgetBotWheelData {
    unsigned char pad_00[0x4];
    GadgetBotWheelCanMoveFunc canMove;  /* 0x04 */
    void *context;                      /* 0x08 */
};

struct GadgetBotWheelMoby {
    unsigned char pad_00[0x58];
    struct GadgetBotWheelData *data;    /* 0x58 */
};

int GadgetBotWheel_CanMove__FP4Mobyb(struct GadgetBotWheelMoby *self, int unused)
{
    struct GadgetBotWheelData *data = self->data;

    if (data->canMove != 0)
        return data->canMove(data->context);
    return 1;
}
