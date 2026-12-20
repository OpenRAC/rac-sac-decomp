/* GADGET_ResetAllGadgetExperience__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the gadget table and clears the experience word of every gadget
 * that has a data block.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_024368.c.
 */

typedef struct GadgetDataExp {
    char pad_00[0x64];
    int experience;         /* 0x64 */
} GadgetDataExp;

extern GadgetDataExp *GADGET_GetData__FUi(unsigned int index);

void GADGET_ResetAllGadgetExperience__Fv(void)
{
    unsigned int index = 0;
    do {
        GadgetDataExp *data = GADGET_GetData__FUi(index);
        if (data != 0) {
            data->experience = 0;
        }
        index++;
    } while (index < 40);
}
