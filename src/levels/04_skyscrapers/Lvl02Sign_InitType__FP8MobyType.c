/* Lvl02Sign_InitType__FP8MobyType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the sparks of the sign with their material and prepares its shrapnel.
 */

typedef struct MobyType {
    char pad_00[0x4];
    const void *forms; /* 0x04 */
} MobyType;

extern int D_L04_00346020;
typedef struct SparkSystem {
    int id;
} SparkSystem;

extern SparkSystem D_L04_0028A858;
extern char D_L04_003D3248[];
extern const char D_L04_0028A860[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const void *form, const void *config);

void Lvl02Sign_InitType__FP8MobyType(MobyType *type)
{
    D_L04_0028A858.id = SPARK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, D_L04_00346020, 0, 0, 0, 1, 0, 2, 0, 0));
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(D_L04_003D3248, type->forms, D_L04_0028A860);
}
