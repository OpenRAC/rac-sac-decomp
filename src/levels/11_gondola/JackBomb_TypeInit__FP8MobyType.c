/* JackBomb_TypeInit__FP8MobyType -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion effect, finds the bomb's sounds, creates its materials and
 * remembers the first moby of type 0xFBD8CFB5.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
    char pad_40[0xC];
    unsigned short numAlive;        /* 0x4C */
} MobyType;

extern SOUND_ASSET_HANDLE D_L11_003C92A8[];
extern const unsigned int D_L11_002C5A08[];
extern int g_ParticleTextureHandles[];
extern unsigned int D_L11_003CBF04;
extern unsigned int D_L11_003CBF08;
extern unsigned int D_L11_003CBF0C;
extern struct Moby *D_L11_00284D78;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank,
                                                             const unsigned int *ids, int count);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern MobyType *MOBY_GetType__FUi(unsigned int id);

void JackBomb_TypeInit__FP8MobyType(MobyType *type)
{
    MobyType *found;

    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x24);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L11_003C92A8, 0x9EEF046C, D_L11_002C5A08, 3);
    D_L11_003CBF08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[61], 0, 0, 0, 1, 0, 10, 10, 0);
    D_L11_003CBF0C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[62], 0, 0, 0, 1, 0, 10, 10, 0);
    D_L11_003CBF04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 2);
    found = MOBY_GetType__FUi(0xFBD8CFB5);
    D_L11_00284D78 = found->mobys;
}
