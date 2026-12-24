/* Lvl03DanceController_InitType__FP8MobyType -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers two particle systems for each of the three music note textures and sets
 * the textures of the woosh and star materials.
 */

struct MobyType;

typedef struct AnimeWooshConfig {
    unsigned int material;          /* 0x00 */
    char pad_04[0x3C];
} AnimeWooshConfig;

extern int g_ParticleTextureHandles[];
extern int D_L07_0025BFC8[6];
extern AnimeWooshConfig D_L07_0039CEE8;
extern unsigned int D_L07_0039CF28;
extern unsigned int D_L07_0039CF3C;
extern unsigned int D_L07_0039CF74;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int MusicNote_Register__FUi(unsigned int material);

void Lvl03DanceController_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[221], 0, 0, 1, 1, 0, 1, 0, 0);
    D_L07_0025BFC8[0] = MusicNote_Register__FUi(material);
    D_L07_0025BFC8[3] = MusicNote_Register__FUi(material);
    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[222]);
    D_L07_0025BFC8[1] = MusicNote_Register__FUi(material);
    D_L07_0025BFC8[4] = MusicNote_Register__FUi(material);
    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[223]);
    D_L07_0025BFC8[2] = MusicNote_Register__FUi(material);
    D_L07_0025BFC8[5] = MusicNote_Register__FUi(material);
    D_L07_0039CF28 = DRAW_SetMaterialTexHandle__FUii(D_L07_0039CF28, g_ParticleTextureHandles[294]);
    D_L07_0039CF3C = D_L07_0039CF28;
    D_L07_0039CF74 = D_L07_0039CF28;
    D_L07_0039CEE8.material = DRAW_SetMaterialTexHandle__FUii(D_L07_0039CEE8.material, g_ParticleTextureHandles[41]);
}
