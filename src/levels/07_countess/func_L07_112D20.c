/* func_L07_112D20 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the anime woosh effect to its idle state and turns the rendering of
 * the shrub, static and tie meshes back on.
 */

typedef struct WooshState {
    void *params;           /* 0x00 */
    int phase;              /* 0x04 */
    int direction;          /* 0x08 */
    float fade;             /* 0x0C */
    int alpha;              /* 0x10 */
    int lineAlpha;          /* 0x14 */
    int scroll;             /* 0x18 */
} WooshState;

extern WooshState D_L07_0039F230;

extern void AnimeWoosh_ClearDrawMobies__Fv(void);
extern void EngineConfig_EnableRenderShrubMeshes__Fb(int enable);
extern void EngineConfig_EnableRenderStaticMeshes__Fb(int enable);
extern void EngineConfig_EnableRenderTieMeshes__Fb(int enable);

void func_L07_112D20(void)
{
    AnimeWoosh_ClearDrawMobies__Fv();
    D_L07_0039F230.params = 0;
    D_L07_0039F230.phase = -1;
    D_L07_0039F230.direction = 0;
    D_L07_0039F230.fade = 0.0f;
    D_L07_0039F230.alpha = 0;
    D_L07_0039F230.lineAlpha = 0;
    D_L07_0039F230.scroll = 0;
    EngineConfig_EnableRenderShrubMeshes__Fb(1);
    EngineConfig_EnableRenderStaticMeshes__Fb(1);
    EngineConfig_EnableRenderTieMeshes__Fb(1);
}
