/* Lvl04DisguiseCart_TypeInit__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the two glow card materials of the disguise cart their textures.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int g_lvl04DisguiseCart_glowCardMat;
extern unsigned int g_lvl04DisguiseCart_glowCardMat2;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void Lvl04DisguiseCart_TypeInit__FP8MobyType(struct MobyType *type)
{
    g_lvl04DisguiseCart_glowCardMat = DRAW_SetMaterialTexHandle__FUii(
        g_lvl04DisguiseCart_glowCardMat, g_ParticleTextureHandles[296]);
    g_lvl04DisguiseCart_glowCardMat2 = DRAW_SetMaterialTexHandle__FUii(
        g_lvl04DisguiseCart_glowCardMat2, g_ParticleTextureHandles[297]);
}
