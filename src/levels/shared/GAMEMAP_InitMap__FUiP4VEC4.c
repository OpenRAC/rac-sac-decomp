/* GAMEMAP_InitMap__FUiP4VEC4 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the game map for a level once: marks the level as having its
 * map initialised, finds the calibration zone for the player position, sets
 * the calibration, refreshes the loaded texture and decompresses the fog.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

extern unsigned char D_FE_000FB7F0[];
extern unsigned char D_FE_000FB7FC[];
extern unsigned char D_FE_000FB7FD[];
extern unsigned char D_FE_001B2A90[];

extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level);
extern int GAMEMAP_FindCalibrationSubNodeGivenPlayer__FUiP4VEC4(unsigned int idx, VEC4 *pos);
extern int GAMEMAP_SetCalibration__FUiUi(unsigned int slot, unsigned int mode);
extern void GAMEMAP_UpdateLoadedTexture__Fv(void);
extern int GAMEMAP_DecompressFog__FUiUi(unsigned int level, unsigned int mode);

int GAMEMAP_InitMap__FUiP4VEC4(unsigned int idx, VEC4 *pos)
{
    unsigned int zone;

    if (D_FE_000FB7F0[0] != 0) {
        return 0;
    }
    D_FE_001B2A90[idx] = 1;
    if (GAMEMAP_ThisLevelHasMaps__FUi(idx) == 0) {
        return 0;
    }
    zone = GAMEMAP_FindCalibrationSubNodeGivenPlayer__FUiP4VEC4(idx, pos);
    if (GAMEMAP_SetCalibration__FUiUi(idx, zone) == 0) {
        return 0;
    }
    D_FE_000FB7FC[0] = 1;
    D_FE_000FB7FD[0] = 1;
    GAMEMAP_UpdateLoadedTexture__Fv();
    if (GAMEMAP_DecompressFog__FUiUi(idx, zone) == 0) {
        return 0;
    }
    D_FE_000FB7F0[0] = 1;
    return 1;
}
