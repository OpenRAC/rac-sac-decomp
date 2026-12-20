/* GadgetBotWidgetShared_IsWidget__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when the key stored in the moby's state matches one of the
 * nine entries of the widget key table, otherwise 0.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_078CB8.c.
 */

struct MobyState {
    char pad_00[0x30];
    int key;                     /* 0x30 */
};

struct Moby {
    char pad_00[0x40];
    const struct MobyState *state; /* 0x40 */
};

extern int D_L01_0026D098[];

int GadgetBotWidgetShared_IsWidget__FP4Moby(struct Moby *self)
{
    int key = self->state->key;
    int *entry = D_L01_0026D098;
    unsigned int i;

    for (i = 0; i < 9; i++) {
        if (key == *entry)
            return 1;
        entry++;
    }
    return 0;
}
