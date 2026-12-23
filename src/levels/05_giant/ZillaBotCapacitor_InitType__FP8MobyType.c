/* ZillaBotCapacitor_InitType__FP8MobyType -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems of the capacitor and prepares one shrapnel group
 * for each of its damaged forms.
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
    char pad_1C[4];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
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
extern int D_L05_00203718;
extern int D_L05_0020371C;
extern int D_L05_00203784;
extern const unsigned int D_L05_002391F8[];
extern LWSHRAPNEL_Group D_L05_003376FC[];
extern struct LWSHRAPNEL_Config D_L05_00203788;

extern int EnergySpiral_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int ElectricLine_Register__FUi(unsigned int material);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
    LWSHRAPNEL_Group *group, const MobyForm *form, const struct LWSHRAPNEL_Config *config);

void ZillaBotCapacitor_InitType__FP8MobyType(MobyType *self)
{
    unsigned int i;

    D_L05_00203718 = EnergySpiral_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        16, g_ParticleTextureHandles[301], 0, 1, 0, 1);
    D_L05_0020371C = ElectricLine_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[72], 0, 1, 1, 0, 0, 3, 4, 0));
    D_L05_00203784 = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[96], 0, 0, 1, 1, 0, 2, 0, 0));

    for (i = 0; i < 3; i++) {
        MobyForm *form = 0;
        MobyType *type = MOBY_GetType__FUi(0x69657FF4);
        unsigned int j;

        for (j = 0; j < type->numForms; j++) {
            MobyForm *candidate = &type->forms[j];

            if (candidate->id == D_L05_002391F8[i + 1]) {
                form = candidate;
                break;
            }
        }
        if (form != 0 && form->flags != 0 && form->model != 0 && form->model->numPieces != 0)
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
                &D_L05_003376FC[i + 1], form, &D_L05_00203788);
    }
}
