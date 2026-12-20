/* MCPFONT_RegisterFontTextures__Fv -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once only: looks up the two font assets, points each slot at its payload
 * and registers each non-null payload as a texture.
 *
 * Adapted from rac5-sm-decomp src/boot/MCPFONT_RegisterFontTextures__Fv.c.
 */

extern unsigned char D_FE_00108690;
extern unsigned char *D_FE_001BEE30[2];
extern int D_FE_001BEE38;
extern int D_FE_001BEE3C;

extern void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);
extern int TEXMGR_LoadTextureFromMemory__FPvUibPbT2N22(void *data, unsigned int size, int a, unsigned char *b, int c, int d, int e);

void MCPFONT_RegisterFontTextures__Fv(void)
{
    unsigned char local[2];
    void *asset;

    if (D_FE_00108690 == 0) {
        D_FE_00108690 = 1;
        asset = LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x7C, 11);
        if (asset != 0) {
            D_FE_001BEE30[0] = (unsigned char *)asset + 0xC0;
        }
        if (D_FE_001BEE30[0] != 0) {
            local[0] = 0;
            D_FE_001BEE38 = TEXMGR_LoadTextureFromMemory__FPvUibPbT2N22(D_FE_001BEE30[0], 0x10420, 1, &local[0], 1, 1, 0);
        }
        asset = LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x7D, 11);
        if (asset != 0) {
            D_FE_001BEE30[1] = (unsigned char *)asset + 0xC0;
        }
        if (D_FE_001BEE30[1] != 0) {
            local[1] = 0;
            D_FE_001BEE3C = TEXMGR_LoadTextureFromMemory__FPvUibPbT2N22(D_FE_001BEE30[1], 0x10420, 1, &local[1], 1, 1, 0);
        }
    }
}
