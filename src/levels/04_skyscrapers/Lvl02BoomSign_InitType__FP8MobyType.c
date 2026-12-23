/* Lvl02BoomSign_InitType__FP8MobyType -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a shrapnel group for every form that has a breakable model, then
 * registers the screen flash used by the explosion.
 */

typedef struct BreakModel {
    int unk_00;
    void *pieces; /* 0x04 */
} BreakModel;

typedef struct MobyForm {
    int unk_00;
    int flags; /* 0x04 */
    char pad_08[0x10];
    BreakModel *breakModel; /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms; /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms; /* 0x48 */
} MobyType;

typedef struct ShrapnelGroup {
    char pad_00[0x34];
} ShrapnelGroup;

extern ShrapnelGroup D_L04_003D2F08[];
extern char D_L04_0028A740[];
extern int D_L04_0028A6F4;
extern char g_l2bs_flash_config[];
extern int g_ParticleTextureHandles[];

extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const void *form, const void *config);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SCREENFLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(char *config);

void Lvl02BoomSign_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    for (i = 0; i < type->numForms; i++) {
        MobyForm *form = &type->forms[i];

        if (form != 0 && form->flags != 0 && form->breakModel != 0 && form->breakModel->pieces != 0) {
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(&D_L04_003D2F08[i], form, D_L04_0028A740);
        }
    }

    D_L04_0028A6F4 = SCREENFLASH_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(g_l2bs_flash_config);
}
