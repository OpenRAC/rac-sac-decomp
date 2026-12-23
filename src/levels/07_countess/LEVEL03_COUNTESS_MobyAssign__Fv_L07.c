/* LEVEL03_COUNTESS_MobyAssign__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the level id and the WAD file name for the Countess level, and
 * points the global moby table at this level's table.
 */

extern int G_levelId;
extern char G_wadFilename[];
extern int sprintf(char *out, const char *format, ...);
extern char D_L07_00297EA8[];
extern char LEVEL03_COUNTESS_s_wadFilename[];
extern int LEVEL03_COUNTESS_s_nMobyTableEntries;
extern char LEVEL03_COUNTESS_s_mobyTable[];
extern void *G_mobyTable;
extern int G_nMobyTableEntries;

void LEVEL03_COUNTESS_MobyAssign__Fv(void)
{
    G_levelId = 7;
    sprintf(G_wadFilename, D_L07_00297EA8, LEVEL03_COUNTESS_s_wadFilename);
    G_mobyTable = LEVEL03_COUNTESS_s_mobyTable;
    G_nMobyTableEntries = LEVEL03_COUNTESS_s_nMobyTableEntries;
}
