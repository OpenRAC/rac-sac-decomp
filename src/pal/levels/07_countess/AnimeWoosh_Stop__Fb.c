/* AnimeWoosh_Stop__Fb -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the woosh effect, by fading it out or at once, and shows the level
 * meshes again.
 */

typedef struct Moby Moby;

typedef struct DrawObjManager {
    char pad_00000[0x2CB24];
    Moby *wooshMobies[4]; /* 0x2CB24 */
    int field_2C434;      /* 0x2CB34 */
} DrawObjManager;

typedef struct {
    DrawObjManager *instance;
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

extern const void *D_L07_0039F230; /* configuration of the running effect */
extern int D_L07_0039F234;         /* its mode */
extern void AnimeWoosh_ClearDrawMobies__Fv(void);
extern void EngineConfig_EnableRenderShrubMeshes__Fb(unsigned char enable);
extern void EngineConfig_EnableRenderStaticMeshes__Fb(unsigned char enable);
extern void EngineConfig_EnableRenderTieMeshes__Fb(unsigned char enable);

void AnimeWoosh_Stop__Fb(int fade)
{
    if (fade) {
        D_L07_0039F234 = 2;
    } else {
        AnimeWoosh_ClearDrawMobies__Fv();
        D_L07_0039F230 = 0;
        _14DrawObjManager$s_singletonInstance.instance->field_2C434 = 1;
    }
    EngineConfig_EnableRenderShrubMeshes__Fb(1);
    EngineConfig_EnableRenderStaticMeshes__Fb(1);
    EngineConfig_EnableRenderTieMeshes__Fb(1);
}
