/* Init__12TeleportType -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the teleport effects, the four materials they are drawn
 * with and their particle system.
 */

struct ACTOR_Troupe;
struct ACTOR_Type;
struct GENPAR_UVColorVelConfig;

extern struct ACTOR_Troupe D_L01_003B3208;
extern const struct ACTOR_Type D_L01_002AF380;
extern struct GENPAR_UVColorVelConfig D_L01_0026D000;
extern int g_ParticleTextureHandles[];
extern unsigned int g_glow_mat;
extern unsigned int g_detail_mat;
extern unsigned int g_part_mat;
extern unsigned int g_flash_mat;
extern int g_teleparticleID;
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(struct ACTOR_Troupe *troupe, const struct ACTOR_Type *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_UVColorVelRegister__FUi(unsigned int material);
extern void GENPAR_UVColorVelRefreshConfig__FP23GENPAR_UVColorVelConfigUi(struct GENPAR_UVColorVelConfig *config, unsigned int material);

/* Registers a particle system drawn with the material. */
static __inline__ void RegisterParticles(int *system, unsigned int material)
{
    *system = GENPAR_UVColorVelRegister__FUi(material);
}

void Init__12TeleportType(void)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B3208, &D_L01_002AF380);
    g_glow_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[10], 0, 0, 1, 1, 1, 1, 7, 0);
    g_detail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, g_ParticleTextureHandles[291], 0, 0, 1, 0, 0, 1, 7, 0);
    g_part_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[233], 0, 0, 1, 1, 0, 1, 10, 2);
    g_flash_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, g_ParticleTextureHandles[288], 0, 0, 1, 1, 1, 1, 7, 0);
    RegisterParticles(&g_teleparticleID, g_part_mat);
    GENPAR_UVColorVelRefreshConfig__FP23GENPAR_UVColorVelConfigUi(&D_L01_0026D000, g_part_mat);
}
