/* Level01Door_TypeInit__FP8MobyType -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the door's effect material and looks up its two sounds.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

extern int D_L01_0032570C;
extern unsigned int D_L01_003B1F14;
extern SOUND_ASSET_HANDLE D_L01_003AFEF8;
extern SOUND_ASSET_HANDLE D_L01_003AFF00;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Level01Door_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L01_003B1F14 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x1A, D_L01_0032570C, 0, 1, 1, 1, 0, 3, 10, 2);
    LoadSound(&D_L01_003AFEF8, 0x6DBE0EA3, 0x05A24009);
    LoadSound(&D_L01_003AFF00, 0x6DBE0EA3, 0xCC947B6D);
}
