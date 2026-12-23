/* NapalmBubble_InitType__FP8MobyType -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system, the firecracker effect, the sludge and the two
 * sounds that the napalm bubbles use.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

struct PAR_Group;

extern int g_ParticleTextureHandles[];
extern int D_L03_00295EA8;
extern int D_L03_00295EAC;
extern SOUND_ASSET_HANDLE D_L03_003DA708;
extern SOUND_ASSET_HANDLE D_L03_003DA710;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void NapalmBubble_PartUpdateOnly__FP9PAR_Group(struct PAR_Group *group);
extern void FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v(int *system, unsigned int material, int *trailSystem, unsigned int trailMaterial, void (*update)(struct PAR_Group *));
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void SludgeArmor_Register__Fv(void);
struct MobyType;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void NapalmBubble_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;
    unsigned int trailMaterial;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[279], 0, 1, 1, 0, 1, 1, 6, 0);
    trailMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[281], 0, 0, 1, 0, 1, 1, 6, 0);
    FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v(&D_L03_00295EA8, material, &D_L03_00295EAC, trailMaterial, NapalmBubble_PartUpdateOnly__FP9PAR_Group);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(28);
    SludgeArmor_Register__Fv();
    LoadSound(&D_L03_003DA708, 0x36919224, 0xBF01D001);
    LoadSound(&D_L03_003DA710, 0x36919224, 0x5B3CEC8A);
}
