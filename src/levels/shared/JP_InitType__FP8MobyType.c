/* JP_InitType__FP8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material and the spark system of this object type and finds its two sounds.
 * The sound search also returns the address of its output, which is not used.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];                         /* 0x0 */
} SOUND_ASSET_HANDLE;

extern int D_L04_00345FCC;
extern unsigned int D_L04_003D2964;
extern SOUND_ASSET_HANDLE D_L04_003D0A90;
extern SOUND_ASSET_HANDLE D_L04_003D0A98;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SparkSprite_RegisterFastSystem__FUi(unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void JP_InitType__FP8MobyType(MobyType *type)
{
    D_L04_003D2964 = SparkSprite_RegisterFastSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x10, D_L04_00345FCC, 0, 1, 1, 1, 0, 3, 0, 0));
    LoadSound(&D_L04_003D0A98, 0xBE552A2A, 0x36702961);
    LoadSound(&D_L04_003D0A90, 0xBE552A2A, 0x98CC8C2B);
}
