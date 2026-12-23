/* Init__15StaticTrailType -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the trail troupe and registers the spark particles and the footprint
 * decal with their materials.
 */

extern char D_L19_003C3788[];           /* trail troupe */
extern const char D_L19_002BDA70[];     /* actor type */
extern int D_L19_00279150;              /* spark particle system */
extern int D_L19_00279184;              /* footprint decal */
extern char D_L19_00279240[];           /* footprint colour ramp */
extern char D_L19_00279260[];           /* footprint volume */
extern int g_ParticleTextureHandles[];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zWrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(
    unsigned int material, void *ramp, void *volume, void (*update)(void *group));

void Init__15StaticTrailType(void *self)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L19_003C3788, D_L19_002BDA70);
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[288], 0, 0, 1, 0, 1, 3, 5, 0);
    D_L19_00279150 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[288], 0, 0, 1, 0, 1, 3, 5, 0));
    D_L19_00279184 = Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[320], 0, 0, 1, 1, 0, 3, 6, 0),
        D_L19_00279240, D_L19_00279260, 0);
}
