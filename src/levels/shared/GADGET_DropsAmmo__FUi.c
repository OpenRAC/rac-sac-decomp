/* GADGET_DropsAmmo__FUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 for gadget ids at or above 0x28; otherwise returns 1 only when
 * three flag fields of the gadget's data definition are all non-zero.
 *
 * Adapted from rac5-sm src/levels/01_pokitaru/LEVEL_01_025040.c.
 */

struct GadgetDataDef {
    char pad_00[0x40];
    int f_40;
    int f_44;
    int f_48;
};

extern struct GadgetDataDef *GADGET_GetDataDef__FUi(unsigned int id);

int GADGET_DropsAmmo__FUi(unsigned int id)
{
    struct GadgetDataDef *d;

    if (id < 0x28) {
        d = GADGET_GetDataDef__FUi(id);
        if (d->f_40 == 0 || d->f_48 == 0 || d->f_44 == 0) {
            return 0;
        }
    }
    return 1;
}
