/* GADGET_GetData__FUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the record of a gadget, or 0 when the id is out of range.
 */

typedef struct GadgetDef GadgetDef;

typedef struct GadgetData {
    char pad_00[0x10];
    GadgetDef *levels[19];      /* 0x10 */
    unsigned int powerLevel;    /* 0x5C */
    char pad_60[0x14];
} GadgetData;                   /* 0x74 */

extern GadgetData GADGET_g_GadgetList[0x28];

GadgetData *GADGET_GetData__FUi(unsigned int gadget)
{
    if (gadget >= 0x28) {
        return 0;
    }
    return &GADGET_g_GadgetList[gadget];
}
