/* GAMEMAP_Update__FP4VEC4 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame map update: when the current map slot has a table entry and the
 * map is valid, refreshes calibration and, if the selected map changed,
 * rebuilds the fog and control textures; then updates the fog map at pos.
 */

extern char D_FE_001B2A90[];
extern int D_FE_000FB7F4;
extern int D_FE_000FB7F8;

extern int GAMEMAP_IsMapValid__Fv(void);
extern void GAMEMAP_UpdateCalibration__FUiP4VEC4(int slot, float *pos);
extern void GAMEMAP_SetMapTexturesToDirty__Fv(void);
extern void GAMEMAP_CompressFog__FUiUi(int a, int b);
extern void GAMEMAP_DecompressCurrentFog__Fv(void);
extern void GAMEMAP_UpdateLoadedControlTexture__FUiUi(int a, int b);
extern void GAMEMAP_UpdateFogMap__FP4VEC4(float *pos);

void GAMEMAP_Update__FP4VEC4(float *pos)
{
    int old;

    if (D_FE_001B2A90[D_FE_000FB7F4] == 0) {
        return;
    }
    if (GAMEMAP_IsMapValid__Fv() == 0) {
        return;
    }
    old = D_FE_000FB7F8;
    GAMEMAP_UpdateCalibration__FUiP4VEC4(D_FE_000FB7F4, pos);
    if (old != D_FE_000FB7F8) {
        GAMEMAP_SetMapTexturesToDirty__Fv();
        GAMEMAP_CompressFog__FUiUi(D_FE_000FB7F4, old);
        GAMEMAP_DecompressCurrentFog__Fv();
        GAMEMAP_UpdateLoadedControlTexture__FUiUi(D_FE_000FB7F4, D_FE_000FB7F8);
    }
    GAMEMAP_UpdateFogMap__FP4VEC4(pos);
}
