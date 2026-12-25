/* SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the skin may be changed on the current level: levels 8, 21 and
 * 24 do not allow it.
 */

extern int G_levelId;

int SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv(void)
{
    if (G_levelId == 24 || G_levelId == 21 || G_levelId == 8) {
        return 0;
    }
    return 1;
}
