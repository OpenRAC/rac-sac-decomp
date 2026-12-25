/* GADGET_GetDefAtLevel__FUiUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the definition of a gadget at the given level, or 0 when the gadget
 * id is out of range.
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

GadgetDef *GADGET_GetDefAtLevel__FUiUi(unsigned int gadget, unsigned int level)
{
    if (gadget >= 0x28) {
        return 0;
    }
    return GADGET_g_GadgetList[gadget].levels[level];
}
