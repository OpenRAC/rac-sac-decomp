/* LEVEL09_CARCHASE_MobyAssign__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes this level the current one: sets the level number, the name of its
 * moby wad file, and the moby table with its entry count.
 */

typedef struct MobyTableEntry MobyTableEntry;

extern int G_levelId;
extern char G_wadFilename[];
extern MobyTableEntry *G_mobyTable;
extern int G_nMobyTableEntries;

extern const char D_L26_00236CA0[]; /* format */
extern char D_L26_00238F98[]; /* wad file name */
extern MobyTableEntry D_L26_002392A8[]; /* moby table */

extern int sprintf(char *out, const char *format, ...);

void LEVEL09_CARCHASE_MobyAssign__Fv(void)
{
    G_levelId = 26;
    sprintf(G_wadFilename, D_L26_00236CA0, D_L26_00238F98);
    G_mobyTable = D_L26_002392A8;
    G_nMobyTableEntries = 50;
}
