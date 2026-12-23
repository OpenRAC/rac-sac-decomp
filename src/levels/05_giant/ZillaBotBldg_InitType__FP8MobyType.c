/* ZillaBotBldg_InitType__FP8MobyType -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the effects of the buildings and prepares one shrapnel group for each form
 * that has a model to break.
 * Adapted from rac-sac-decomp src/levels/05_giant/ZillaBotCapacitor_InitType__FP8MobyType.c.
 */

typedef struct MobyFormModel {
    char pad_00[4];
    int numPieces;                  /* 0x04 */
} MobyFormModel;

typedef struct MobyForm {
    char pad_00[4];
    int flags;                      /* 0x04 */
    char pad_08[0x10];
    MobyFormModel *model;           /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x34];
} LWSHRAPNEL_Group;

struct LWSHRAPNEL_Config;

extern int g_ParticleTextureHandles[];
extern int D_L05_00203630;
extern int D_L05_00203634;
extern int D_L05_00203638;
extern struct LWSHRAPNEL_Config D_L05_00203698;
extern LWSHRAPNEL_Group D_L05_00337590[];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DUST_RegisterWaveSystem__FUi(unsigned int material);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
    LWSHRAPNEL_Group *group, const MobyForm *form, const struct LWSHRAPNEL_Config *config);

void ZillaBotBldg_InitType__FP8MobyType(MobyType *self)
{
    unsigned int i;

    D_L05_00203630 = 0;
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(3);
    D_L05_00203634 = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        11, g_ParticleTextureHandles[35], 0, 0, 1, 1, 1);
    for (i = 0; i < self->numForms; i++) {
        MobyForm *form = &self->forms[i];

        if (form != 0 && form->flags != 0 && form->model != 0 && form->model->numPieces != 0)
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
                &D_L05_00337590[i], form, &D_L05_00203698);
    }
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(25);
    D_L05_00203638 = DUST_RegisterWaveSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[60], 0, 0, 1, 1, 0, 1, 6, 0));
}
