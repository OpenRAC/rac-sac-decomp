/* AmoeboidSmall_InitType__FP8MobyType -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the splash, the flying goo and streak particles and the sound of the
 * small amoeboid.
 */

typedef struct SoundHandle {
    unsigned int bank;                      /* 0x00 */
    unsigned int id;                        /* 0x04 */
} SoundHandle;

extern SoundHandle D_L16_003B7520;
extern int D_L16_00275CB8;
extern int D_L16_00275CBC;
extern int D_L16_00275C60;
extern int g_ParticleTextureHandles[];
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v(int *goo, unsigned int gooMaterial, int *bubble, unsigned int bubbleMaterial, void (*update)(struct PAR_Group *group));
extern void LOADER_FindSound__FUiUi(SoundHandle *out, unsigned int bank, unsigned int id);
extern void AmoeboidSmall_NapalmBubble_PartUpdateOnly__FP9PAR_Group(struct PAR_Group *group);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

static __inline__ void LoadSound(SoundHandle *out, unsigned int bank, unsigned int id)
{
    SoundHandle found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void AmoeboidSmall_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int gooMaterial;
    unsigned int bubbleMaterial;

    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(22);
    gooMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[279], 0, 1, 1, 0, 1, 1, 6, 0);
    bubbleMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[281], 0, 0, 1, 0, 1, 1, 6, 0);
    FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v(&D_L16_00275CB8, gooMaterial, &D_L16_00275CBC, bubbleMaterial, AmoeboidSmall_NapalmBubble_PartUpdateOnly__FP9PAR_Group);
    D_L16_00275C60 = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[279], 0, 0, 1, 0, 1, 1, 5, 0));
    LoadSound(&D_L16_003B7520, 0xAA2CD93E, 0x28087976);
}
