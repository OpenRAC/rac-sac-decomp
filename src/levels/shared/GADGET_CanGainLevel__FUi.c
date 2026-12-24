/* GADGET_CanGainLevel__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a gadget can still go up one level: its current level must
 * have an experience threshold and must not be the last of the eight levels.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_024728.c.
 */

typedef struct GadgetDef {
    char pad_00[0x34];
    unsigned int threshold; /* 0x34 */
} GadgetDef;

extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern GadgetDef *GADGET_GetDefAtLevel__FUiUi(unsigned int gadget, unsigned int level);

long long GADGET_CanGainLevel__FUi(unsigned int gadget)
{
    unsigned int level;
    long long result;
    GadgetDef *def;

    result = 0;
    level = GADGET_GetCurrentPowerLevel__FUi(gadget);
    def = GADGET_GetDefAtLevel__FUiUi(gadget, level);
    if (def->threshold != 0) {
        int below = level + 1 < 8;
        result = below;
    }
    return result;
}
