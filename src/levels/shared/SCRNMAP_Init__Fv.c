/* SCRNMAP_Init__Fv -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the map screen: releases and refreshes the map buffers,
 * and when the map is valid, centres the view on the marker, resets the
 * mission list and records that the map has been seen.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C5308.c.
 */

extern void SCRNMAP_InitScissorStructure__Fv(void);
extern void GAMEMAP_ReleaseMapBuffers__Fv(void);
extern int GAMEMAP_AreMapTexturesDirty__Fv(void);
extern void GAMEMAP_UpdateLoadedTexture__Fv(void);
extern int GAMEMAP_IsMapValid__Fv(void);
extern void GAMEMAP_CreateMapBlend__Fv(void);
extern float g_MarkerX;
extern float g_MarkerY;
extern void GAMEMAP_WorldToMap__FffPfT2(float x, float y, float *a, float *b);
extern void SCRNMAP_CenterMapAround__Fss(short x, short y);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern void MISSION_UpdateMissionStates__Fv(void);
extern void *memset(void *p, int c, unsigned int n);
extern int GAMEMAP_GetCurrentCalibrationLevel__Fv(void);
extern int MISSION_GetSortedMissionList__FPP8tMISSIONiUib(char *list, int level, unsigned int count, int flag);
extern short D_L01_002630E8;
extern int D_L01_00263074;
extern char D_L01_003A8AE8[];
extern char G_SCRNMAP_HasSeenMap;

void SCRNMAP_Init__Fv(void)
{
    float v[2];
    int r;

    SCRNMAP_InitScissorStructure__Fv();
    GAMEMAP_ReleaseMapBuffers__Fv();
    if (GAMEMAP_AreMapTexturesDirty__Fv()) {
        GAMEMAP_UpdateLoadedTexture__Fv();
    }
    if (GAMEMAP_IsMapValid__Fv()) {
        GAMEMAP_CreateMapBlend__Fv();
        v[1] = v[0] = 0.0f;
        GAMEMAP_WorldToMap__FffPfT2(g_MarkerX, g_MarkerY, &v[0], &v[1]);
        SCRNMAP_CenterMapAround__Fss((short)(int)v[0], (short)(int)v[1]);
        D_L01_002630E8 = TEXMGR_GetWidth__FUi(0x26);
        MISSION_UpdateMissionStates__Fv();
        memset(D_L01_003A8AE8, 0, 0x400);
        r = GAMEMAP_GetCurrentCalibrationLevel__Fv();
        D_L01_00263074 = 0;
        if (r >= 0) {
            D_L01_00263074 = MISSION_GetSortedMissionList__FPP8tMISSIONiUib(D_L01_003A8AE8, r, 5, 1);
        }
    }
    G_SCRNMAP_HasSeenMap = 1;
}
