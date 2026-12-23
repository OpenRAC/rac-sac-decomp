/* LockShield_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material of the lock shields and registers their energy field with it.
 */

typedef struct MobyType MobyType;
typedef struct EnergyFieldConfig EnergyFieldConfig;

extern int D_L28_002B360C;
extern int D_L28_0020509C;
extern const EnergyFieldConfig D_L28_0023C828;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern int EnergyField_Register__FUiPC17EnergyFieldConfig(unsigned int material,
                                                          const EnergyFieldConfig *config);

void LockShield_InitType__FP8MobyType(MobyType *type)
{
    D_L28_0020509C = EnergyField_Register__FUiPC17EnergyFieldConfig(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L28_002B360C, 0, 0, 1, 1, 0, 3, 0, 0),
        &D_L28_0023C828);
}
