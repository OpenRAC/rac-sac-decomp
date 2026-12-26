/* SCRNVENDOR_RenderMoby__Fv -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Streams in the picture of the item shown by the vendor screen and draws it.
 */

typedef struct DrawObjManager DrawObjManager;
typedef struct AglTexture AglTexture;
typedef struct MobyForm MobyForm;

typedef struct DrawObjManagerRef {
    DrawObjManager *instance;
} DrawObjManagerRef;

extern MobyForm *D_L01_003A99F8;
extern unsigned int D_L01_00266F74;
extern unsigned int D_L01_00266F78;
extern const char D_L01_002A0898[];
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

extern const char *SCRNVENDOR_ToStreamTxtID__FP8MobyForm(MobyForm *form);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void LoadStreamTxtEntry__14DrawObjManagerUiPCc(DrawObjManager *mgr, unsigned int slot, const char *name);
extern AglTexture *GetCurrentStreamTexture__14DrawObjManagerUi(DrawObjManager *mgr, unsigned int slot);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(AglTexture *tex, short x, short y, short width, short height, unsigned int color);

void SCRNVENDOR_RenderMoby__Fv(void)
{
    if (D_L01_003A99F8 != 0 && (D_L01_00266F74 != 0 || D_L01_00266F78 != 0)) {
        DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

        LoadStreamTxtEntry__14DrawObjManagerUiPCc(mgr, 0,
            Make__9ApeStringPCce(D_L01_002A0898, SCRNVENDOR_ToStreamTxtID__FP8MobyForm(D_L01_003A99F8)));
        HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(
            GetCurrentStreamTexture__14DrawObjManagerUi(_14DrawObjManager$s_singletonInstance.instance, 0),
            0x20, 0x32, 0xE3, 0xA0, 0xFFFFFFFF);
    }
}
