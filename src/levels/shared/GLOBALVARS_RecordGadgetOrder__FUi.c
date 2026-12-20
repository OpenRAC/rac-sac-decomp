/* GLOBALVARS_RecordGadgetOrder__FUi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a gadget id to the 40-slot gadget order list unless it is
 * already present. Returns 1 when the id was added, otherwise 0.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_027760.c.
 */

typedef struct {
    char pad_00[0x48];
    unsigned int order[40];     /* 0x48 */
    unsigned int count;         /* 0xE8 */
} GadgetOrderGV;

extern GadgetOrderGV *pGV;

unsigned int GLOBALVARS_RecordGadgetOrder__FUi(unsigned int gadget)
{
    unsigned int result = 0;
    unsigned int i;
    int found;

    if (pGV->count + 1 < 0x28) {
        found = 0;
        for (i = 0; i < 0x28; i++) {
            if (pGV->order[i] == gadget) {
                found = 1;
                break;
            }
        }
        if (!found) {
            GadgetOrderGV *gv = pGV;
            unsigned int n = gv->count;

            gv->order[n] = gadget;
            gv->count = n + 1;
            result = 1;
        }
    }
    return result;
}
