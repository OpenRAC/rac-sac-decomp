/* GLOBALVARS_SaveLevelData__FUi -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the current level's data block over its saved copy.
 */

typedef struct LevelData {
    unsigned char bytes[0x100];
} LevelData;

extern LevelData D_L01_002535B8;
extern LevelData D_L01_002536B8;

void GLOBALVARS_SaveLevelData__FUi(unsigned int level)
{
    D_L01_002536B8 = D_L01_002535B8;
}
