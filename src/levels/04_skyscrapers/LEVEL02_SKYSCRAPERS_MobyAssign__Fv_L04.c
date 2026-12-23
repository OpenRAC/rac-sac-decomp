/* LEVEL02_SKYSCRAPERS_MobyAssign__Fv -- 92 bytes.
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

extern const char D_L04_002CB368[];
extern char LEVEL02_SKYSCRAPERS_s_wadFilename[];
extern MobyTableEntry LEVEL02_SKYSCRAPERS_s_mobyTable[];
extern int LEVEL02_SKYSCRAPERS_s_nMobyTableEntries;

extern int sprintf(char *out, const char *format, ...);

void LEVEL02_SKYSCRAPERS_MobyAssign__Fv(void)
{
    G_levelId = 4;
    sprintf(G_wadFilename, D_L04_002CB368, LEVEL02_SKYSCRAPERS_s_wadFilename);
    G_mobyTable = LEVEL02_SKYSCRAPERS_s_mobyTable;
    G_nMobyTableEntries = LEVEL02_SKYSCRAPERS_s_nMobyTableEntries;
}
