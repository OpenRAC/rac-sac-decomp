/* MineLauncher_PreDrawCallback__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a spark card on each of the three prongs of the mine launcher while its
 * sparks are switched on.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct MineLauncherState {
    int unk_00;
    int sparksOn; /* 0x4 */
} MineLauncherState;

typedef struct Moby {
    char pad_00[0x58];
    MineLauncherState *state; /* 0x58 */
} Moby;

extern unsigned int g_mlSparkDrawMaterial;
extern void MineLauncher_UpdateProngData__FP4Moby(Moby *moby);
extern int MineLauncher_GetProngLocation__FP4MobyiPP4VEC3(Moby *moby, int prong, VEC3 **location);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *context,
    const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, int index,
    float u0, float v0, float u1, float v1);

void MineLauncher_PreDrawCallback__FP4Moby(Moby *moby)
{
    MineLauncherState *state = moby->state;

    MineLauncher_UpdateProngData__FP4Moby(moby);
    if (state->sparksOn) {
        const DRAW_RenderContext *context = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(g_mlSparkDrawMaterial));
        VEC3 *location;

        MineLauncher_GetProngLocation__FP4MobyiPP4VEC3(moby, 0, &location);
        DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(context, location, g_mlSparkDrawMaterial,
            0.5f, 0.5f, 0xFFFFFFFF, 100, 0.0f, 1.0f, 0.0f, 0.5f);
        MineLauncher_GetProngLocation__FP4MobyiPP4VEC3(moby, 1, &location);
        DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(context, location, g_mlSparkDrawMaterial,
            0.5f, 0.5f, 0xFFFFFFFF, 100, 0.0f, 1.0f, 0.0f, 0.5f);
        MineLauncher_GetProngLocation__FP4MobyiPP4VEC3(moby, 2, &location);
        DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(context, location, g_mlSparkDrawMaterial,
            0.5f, 0.5f, 0xFFFFFFFF, 100, 0.0f, 1.0f, 0.0f, 0.5f);
    }
}
