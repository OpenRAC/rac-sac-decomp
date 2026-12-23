/* LEVEL01_MUSEUM_MobyAssign__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the museum level: its number, archive file name and moby table.
 */

struct MobyTableEntry;

extern int LEVEL01_MUSEUM_s_levelId;
extern char LEVEL01_MUSEUM_s_wadFilename[];
extern int LEVEL01_MUSEUM_s_nMobyTableEntries;
extern struct MobyTableEntry LEVEL01_MUSEUM_s_mobyTable[];
extern const char D_L01_002AA9D0[];
extern int G_levelId;
extern char G_wadFilename[];
extern struct MobyTableEntry *G_mobyTable;
extern int G_nMobyTableEntries;

extern int sprintf(char *out, const char *format, ...);

void LEVEL01_MUSEUM_MobyAssign__Fv(void)
{
    G_levelId = LEVEL01_MUSEUM_s_levelId;
    sprintf(G_wadFilename, D_L01_002AA9D0, LEVEL01_MUSEUM_s_wadFilename);
    G_mobyTable = LEVEL01_MUSEUM_s_mobyTable;
    G_nMobyTableEntries = LEVEL01_MUSEUM_s_nMobyTableEntries;
}
