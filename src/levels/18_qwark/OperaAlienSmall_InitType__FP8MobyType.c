/* OperaAlienSmall_InitType__FP8MobyType -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the type of the small opera aliens and registers the system of the
 * decals that they leave on the ground.
 */

typedef struct MobyType MobyType;
typedef struct DECAL_CSRampConfig DECAL_CSRampConfig;
typedef struct DECAL_CircleVolume DECAL_CircleVolume;
typedef struct PAR_Group PAR_Group;

extern int D_L18_002C3FB0;
extern MobyType *D_L18_00214104;
extern int D_L18_00214108;
extern char D_L18_002141A0[];
extern char D_L18_002141C0[];

extern void OperaShared_Init__Fv(void);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(DECAL_CSRampConfig *config);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(DECAL_CircleVolume *volume);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material,
                                                        void (*update)(PAR_Group *group));

void OperaAlienSmall_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    OperaShared_Init__Fv();
    D_L18_00214104 = type;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L18_002C3FB0, 0, 0, 1, 1, 0, 1, 6, 0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig((DECAL_CSRampConfig *)D_L18_002141A0);
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume((DECAL_CircleVolume *)D_L18_002141C0);
    D_L18_00214108 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(material, 0);
}
