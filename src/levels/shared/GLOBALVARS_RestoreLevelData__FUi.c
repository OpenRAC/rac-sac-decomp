/* GLOBALVARS_RestoreLevelData__FUi -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the saved copy of the level data back over the current level's data.
 */

typedef struct LevelData {
    unsigned char bytes[0x100];
} LevelData;

extern LevelData D_FE_000F04E0;
extern LevelData D_FE_000F05E0;

void GLOBALVARS_RestoreLevelData__FUi(unsigned int level)
{
    D_FE_000F04E0 = D_FE_000F05E0;
}
