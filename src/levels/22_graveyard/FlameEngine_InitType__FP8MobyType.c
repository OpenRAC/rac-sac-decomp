/* FlameEngine_InitType__FP8MobyType -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notes the range of the blossom mobys, registers the particle system of the
 * flames and looks their sound up.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

/* One end of a range of mobys. */
typedef struct MobyBound {
    Moby *moby;                     /* 0x00 */
} MobyBound;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];             /* 0x00 */
} SOUND_ASSET_HANDLE;

extern MobyBound D_L22_0027C3E4;
extern MobyBound D_L22_0027C3E8;
extern int D_L22_0027C3EC;
extern int D_L22_003375BC;
extern SOUND_ASSET_HANDLE D_L22_003BEE20;
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void FlameEngine_InitType__FP8MobyType(MobyType *type)
{
    MobyType *blossom = MOBY_GetType__FUi(0xC0078B95);

    D_L22_0027C3E4.moby = blossom->mobys;
    D_L22_0027C3E8.moby = blossom->mobys + blossom->numMobys;
    D_L22_0027C3EC = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L22_003375BC, 0, 0, 1, 1, 0, 1, 10, 0));
    LoadSound(&D_L22_003BEE20, 0x6DBE0EA3, 0x1F5F8F95);
}
