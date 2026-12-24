/* Lvl02GuyWire_InitType__FP8MobyType -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shrapnel of every usable form of the guy wire and registers the
 * three line systems used by its sparks.
 *
 * The retail code itself tests the address of each form against zero, although
 * the address of an array element is never zero in practice.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef struct MobyMesh {
    int unk_00;
    int count;                      /* 0x04 */
} MobyMesh;

typedef struct MobyForm {
    int unk_00;
    int flags;                      /* 0x04 */
    char pad_08[0x10];
    MobyMesh *mesh;                 /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x34];
} LWSHRAPNEL_Group;

typedef struct LWSHRAPNEL_Config LWSHRAPNEL_Config;

typedef int (*LineUpdateFn)(void *vertices, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

extern LWSHRAPNEL_Config D_L04_0028A7D8;
extern LWSHRAPNEL_Group D_L04_003D30A8[];
extern int g_ParticleTextureHandles[];
extern int D_L04_0028A7C8;
extern int D_L04_0028A7CC;
extern int D_L04_0028A7D0;

extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(LWSHRAPNEL_Group *group, const MobyForm *form, const LWSHRAPNEL_Config *config);
extern int Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *vertices, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(int layer, int texture, int zwrite, int colorKey, int bloom, int blend, LineUpdateFn update);

void Lvl02GuyWire_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L04_0028A7D8);
    for (i = 0; i < type->numForms; i++) {
        const MobyForm *form = &type->forms[i];

        if (form != 0 && form->flags != 0 && form->mesh != 0 && form->mesh->count != 0) {
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(&D_L04_003D30A8[i], form, &D_L04_0028A7D8);
        }
    }
    D_L04_0028A7C8 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        0x10, g_ParticleTextureHandles[8], 0, 0, 0, 3, Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L04_0028A7CC = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        0x10, g_ParticleTextureHandles[64], 0, 0, 0, 3, Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L04_0028A7D0 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        0xB, g_ParticleTextureHandles[83], 0, 0, 1, 3, Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
}
