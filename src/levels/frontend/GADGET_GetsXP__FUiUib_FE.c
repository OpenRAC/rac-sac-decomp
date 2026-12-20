/* GADGET_GetsXP__FUiUib -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds experience to a gadget when it can still gain a level; when the new
 * total passes the current level's threshold the gadget levels up and the
 * experience is rebased onto the threshold.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_022238.c.
 */

typedef struct {
    char pad_00[0x64];
    unsigned int xp;            /* 0x64 */
} GadgetData;

typedef struct {
    char pad_00[0x34];
    unsigned int threshold;     /* 0x34 */
} GadgetDef;

extern int GADGET_CanGainLevel__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern GadgetDef *GADGET_GetDefAtLevel__FUiUi(unsigned int gadget, unsigned int level);
extern void GADGET_IncrCurrentGadgetLevel__FUi(unsigned int gadget);

int GADGET_GetsXP__FUiUib(unsigned int gadget, unsigned int amount, unsigned char flag)
{
    GadgetData *data;
    GadgetDef *def;
    unsigned int total;
    unsigned int threshold;

    if (!GADGET_CanGainLevel__FUi(gadget)) {
        return 0;
    }
    data = GADGET_GetData__FUi(gadget);
    def = GADGET_GetDefAtLevel__FUiUi(gadget, GADGET_GetCurrentPowerLevel__FUi(gadget));
    threshold = def->threshold;
    total = data->xp + amount;
    data->xp = total;
    if (threshold < total) {
        data->xp = total - threshold;
        GADGET_IncrCurrentGadgetLevel__FUi(gadget);
        return 1;
    }
    return 0;
}
