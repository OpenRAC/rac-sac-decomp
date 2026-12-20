/* GAMEMAP_SetCalibration__FUiUi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the current map and calibration when the level has a map for them.
 */

extern int GAMEMAP_HacksSayShowMap__FUi(unsigned int slot);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int slot);
extern int *D_FE_000FC670[][3];
extern unsigned int D_FE_000FB7F4;
extern unsigned int D_FE_000FB7F8;

int GAMEMAP_SetCalibration__FUiUi(unsigned int slot, unsigned int mode)
{
    if (GAMEMAP_HacksSayShowMap__FUi(slot) == 0)
        return 0;
    if (GAMEMAP_ThisLevelHasMaps__FUi(slot) == 0)
        return 0;
    if (slot < 0x5E && mode < 3 && D_FE_000FC670[slot][mode] != 0) {
        D_FE_000FB7F4 = slot;
        D_FE_000FB7F8 = mode;
        return 1;
    }
    return 0;
}
