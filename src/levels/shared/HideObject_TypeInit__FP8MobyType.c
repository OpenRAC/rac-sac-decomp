/* HideObject_TypeInit__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the two glow card materials of the hiding objects their particle
 * textures.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int g_hoGlowCardMat;
extern unsigned int g_hoGlowCardMat2;
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void HideObject_TypeInit__FP8MobyType(struct MobyType *type)
{
    g_hoGlowCardMat = DRAW_SetMaterialTexHandle__FUii(g_hoGlowCardMat,
                                                      g_ParticleTextureHandles[296]);
    g_hoGlowCardMat2 = DRAW_SetMaterialTexHandle__FUii(g_hoGlowCardMat2,
                                                       g_ParticleTextureHandles[297]);
}
