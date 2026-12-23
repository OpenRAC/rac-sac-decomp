/* Lvl07GearEventCtrl_InitType__FP8MobyType -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the array of the related mobys, registers the streak particles once
 * and the firecracker effect, and loads the event sound.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x3C - 0x10];
    int numMobys;               /* 0x3C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyPtr {
    Moby *moby;
} MobyPtr;

extern int D_L19_00278780;
extern MobyPtr D_L19_00278778;
extern MobyPtr D_L19_0027877C;
extern int D_L19_00333FA4;
extern SOUND_ASSET_HANDLE D_L19_003BF0F0[];
extern const unsigned int D_L19_002BB6A0[];

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *sounds, unsigned int bank, const unsigned int *ids, int count);

void Lvl07GearEventCtrl_InitType__FP8MobyType(MobyType *self)
{
    MobyType *type = MOBY_GetType__FUi(0x29E37190);

    D_L19_00278778.moby = type->mobys;
    D_L19_0027877C.moby = type->mobys + type->numMobys;
    if (D_L19_00278780 == -1) {
        D_L19_00278780 = STREAK_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x12, D_L19_00333FA4, 0, 0, 1, 1, 0, 3, 10, 0));
    }
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(1);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L19_003BF0F0, 0x6DBE0EA3, D_L19_002BB6A0, 1);
}
