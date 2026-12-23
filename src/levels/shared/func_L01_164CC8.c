/* func_L01_164CC8 -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a spark sprite particle system: the material layer follows from the
 * wanted priority, 4 being the special layer 9.
 */

typedef struct PAR_System PAR_System;
typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef int (*PAR_UpdateFn)(void *particles, int count, const PAR_Group *group,
                            const PAR_UpdateAndTesselateContext *context);
typedef void (*PAR_GroupFn)(PAR_Group *group);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zWrite, int colorKey, int alphaKey, int wrap,
    int bloom, int blend, int format, int prim);
extern int SparkSprite_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *particles, int count, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, PAR_UpdateFn update,
    int particleSize, int extraSize, int maxGroups, PAR_GroupFn init);
extern int g_ParticleTextureHandles[];

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int Max(int a, int b)
{
    return a < b ? b : a;
}

static __inline__ int Clamp(int value, int low, int high)
{
    return Max(Min(value, high), low);
}

void func_L01_164CC8(PAR_System *system, int priority, int texture, int blend,
                     int early)
{
    int zWrite = blend == 0;
    int late = early ^ 1;
    int layer;
    unsigned int material;

    if (priority == 4) {
        layer = 9;
    } else {
        layer = (late ? 23 : 19) - Clamp(priority, 0, 3);
    }
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        layer, g_ParticleTextureHandles[texture], zWrite, 1, 1, 1, 0, blend, 10, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, material, SparkSprite_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext,
        0x44, 0, -1, 0);
}
