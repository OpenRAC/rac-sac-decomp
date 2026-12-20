/* GAMEMAP_GetCurrentCalibration__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the calibration entry for the current level and sub-node, or 0
 * when the level has no map.
 */

extern int D_FE_000FB7F4;
extern int D_FE_000FB7F8;
extern int *D_FE_000FC670[][3];
extern int GAMEMAP_HacksSayShowMap__FUi(unsigned int level);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level);

int *GAMEMAP_GetCurrentCalibration__Fv(void)
{
    if (GAMEMAP_HacksSayShowMap__FUi(D_FE_000FB7F4) == 0)
        return 0;
    if (GAMEMAP_ThisLevelHasMaps__FUi(D_FE_000FB7F4) == 0)
        return 0;
    return D_FE_000FC670[D_FE_000FB7F4][D_FE_000FB7F8];
}
