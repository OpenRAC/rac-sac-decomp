/* GadgetBotPanel_InitType__FP8MobyType -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares one shrapnel group per form of the gadget bot panel, then registers
 * the spark material. Stops early when a form has no usable model.
 */

typedef struct PanelMesh {
    int unk_00;
    void *data;                 /* 0x04 */
} PanelMesh;

typedef struct MobyForm {
    int unk_00;
    int flags;                  /* 0x04 */
    char pad_08[0x10];
    PanelMesh *mesh;            /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;     /* 0x48 */
} MobyType;

typedef struct LWSHRAPNEL_Group { char data[0x34]; } LWSHRAPNEL_Group;
typedef struct LWSHRAPNEL_Config { int data[1]; } LWSHRAPNEL_Config;

extern LWSHRAPNEL_Config D_L04_00289CA8;
extern LWSHRAPNEL_Group D_L04_003D26D8[];
extern int D_L04_00346020;
extern unsigned int D_L04_00289CA4;

extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(LWSHRAPNEL_Group *group, const MobyForm *form, const LWSHRAPNEL_Config *config);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int SPARK_RegisterParticleSystem__FUi(unsigned int material);

void GadgetBotPanel_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    for (i = 0; i < type->numForms; i++) {
        MobyForm *form = &type->forms[i];

        if (!form || !form->flags || !form->mesh || !form->mesh->data)
            return;
        LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L04_00289CA8);
        LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(&D_L04_003D26D8[i], form, &D_L04_00289CA8);
    }
    D_L04_00289CA4 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L04_00346020, 0, 0, 0, 1, 0, 2, 0, 0));
}
