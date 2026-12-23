/* Arena4Camera_TypeInit__FP8MobyType -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the camera's particle effects, its engine ring material and its
 * light ray system.
 */

struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef int (*PAR_UpdateFn)(void *data, int count, const struct PAR_Group *group,
                            const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern int D_L21_0028D104;
extern int D_L21_0028D108;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int EngineRing_Register__FUi(unsigned int material);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(int layer, int texture, int zwrite, int colorKey, int bloom, int blend, PAR_UpdateFn update);
extern int GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int count, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);

static __inline__ void RegisterEngineRing(int *ring, unsigned int material)
{
    *ring = EngineRing_Register__FUi(material);
}

void Arena4Camera_TypeInit__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0xE);
    RegisterEngineRing(&D_L21_0028D104, DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[263], 0, 1, 0, 1, 1, 3, 6, 2));
    D_L21_0028D108 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(11, g_ParticleTextureHandles[76], 0, 0, 1, 1, GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
}
