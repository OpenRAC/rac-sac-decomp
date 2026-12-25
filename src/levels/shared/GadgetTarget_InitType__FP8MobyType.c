/* GadgetTarget_InitType__FP8MobyType -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the flash system of the gadget targets with its material, refreshes
 * the flash of each target kind and remembers the range of target mobys.
 */

typedef struct Moby {
    char data[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int numMobys;               /* 0x3C */
} MobyType;

typedef struct FLASH_EmitterConfig {
    char data[0x48];
} FLASH_EmitterConfig;

typedef struct GadgetTargetData {
    unsigned int id;            /* 0x00 */
    FLASH_EmitterConfig flash;  /* 0x04 */
    char pad_4C[4];
} GadgetTargetData;

extern int D_L11_0033EC3C;
extern int D_L11_00284700;
extern GadgetTargetData D_L11_00284708[5];
/* A global pointer to a moby. */
typedef struct MobyRef {
    Moby *moby;                 /* 0x00 */
} MobyRef;

extern MobyRef g_pFirstGadgetTarget;
extern MobyRef g_pLastGadgetTarget;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config);

void GadgetTarget_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    D_L11_00284700 = FLASH_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L11_0033EC3C, 0, 1, 0, 1, 1, 3, 10, 2));
    for (i = 0; i < 5; i++) {
        FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L11_00284708[i].flash);
    }
    g_pFirstGadgetTarget.moby = type->mobys;
    g_pLastGadgetTarget.moby = type->mobys + type->numMobys;
}
