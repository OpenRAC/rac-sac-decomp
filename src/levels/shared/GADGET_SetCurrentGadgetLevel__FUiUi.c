/* GADGET_SetCurrentGadgetLevel__FUiUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the current level of a gadget; returns 0 when the gadget id or the
 * level is out of range.
 */

typedef struct GadgetDef GadgetDef;

typedef struct GadgetData {
    char pad_00[0x10];
    GadgetDef *levels[8];       /* 0x10 */
    char pad_30[0x2C];
    int powerLevel;             /* 0x5C */
    char pad_60[0x14];
} GadgetData;                   /* 0x74 */

extern GadgetData GADGET_g_GadgetList[0x28];

int GADGET_SetCurrentGadgetLevel__FUiUi(unsigned int gadget, unsigned int level)
{
    if (gadget < 0x28 && level < 8) {
        GADGET_g_GadgetList[gadget].powerLevel = level;
        return 1;
    }
    return 0;
}
