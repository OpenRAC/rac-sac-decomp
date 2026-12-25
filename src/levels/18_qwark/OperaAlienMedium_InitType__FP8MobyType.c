/* OperaAlienMedium_InitType__FP8MobyType -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the shared opera data, then creates the material of the decals
 * of the medium alien, registers their ramp system and remembers the type.
 */

struct MobyType;

extern int D_L18_002C3FB0;          /* decal texture */
extern char D_L18_002140D0[];       /* ramp config */
extern char D_L18_002140F0[];       /* circle volume */
extern struct MobyType *D_L18_00213FF8;
extern int D_L18_00213FF4;          /* ramp system */

extern void OperaShared_Init__Fv(void);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(void *config);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(void *volume);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, void *callback);

void OperaAlienMedium_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    OperaShared_Init__Fv();
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L18_002C3FB0, 0, 0, 1, 1, 0, 1, 6, 0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L18_002140D0);
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(D_L18_002140F0);
    D_L18_00213FF4 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(material, 0);
    D_L18_00213FF8 = type;
}
