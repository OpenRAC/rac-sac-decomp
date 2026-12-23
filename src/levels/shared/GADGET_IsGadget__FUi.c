/* GADGET_IsGadget__FUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the gadget list entry with the given index when it is a gadget, and
 * null for any other category or an index past the end of the list.
 */

#define GADGET_COUNT 40
#define GADGET_CATEGORY_GADGET 1

typedef struct GadgetInfo {
    char pad_00[0x4];
    int category;                   /* 0x04 */
    char pad_08[0x6C];
} GadgetInfo;

extern GadgetInfo GADGET_g_GadgetList[];

GadgetInfo *GADGET_IsGadget__FUi(unsigned int index)
{
    if (index < GADGET_COUNT && GADGET_g_GadgetList[index].category == GADGET_CATEGORY_GADGET) {
        return &GADGET_g_GadgetList[index];
    }
    return 0;
}
