/* GAMEMAP_CompressFog__FUiUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the 4 KB fog buffer of a level that has maps and compresses into it,
 * falling back to the second mode when the first fails.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A7250.c.
 */

extern unsigned char *pGV;
extern void *memset(void *s, int c, unsigned int n);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level);
extern int GAMEMAP_GetFogLevelMultiplier__FUiUi(unsigned int level, unsigned int map);
extern int func_FE_039AF8(unsigned char *buf, int mode);

int GAMEMAP_CompressFog__FUiUi(unsigned int level, unsigned int map)
{
    unsigned char *buf;

    if (!GAMEMAP_ThisLevelHasMaps__FUi(level))
        return 0;
    buf = &pGV[(GAMEMAP_GetFogLevelMultiplier__FUiUi(level, map) << 12) + 0xF00];
    memset(buf, 0, 0x1000);
    if (func_FE_039AF8(buf, 0) < 0)
        func_FE_039AF8(buf, 1);
    return 1;
}
