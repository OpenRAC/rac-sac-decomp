/* ArenaMaceGladiator_InitType__FP8MobyType -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the particle systems, the shockwaves and the sounds shared by all mace
 * gladiators.
 */

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FootstepSounds {
    char pad_00[0x240];
} FootstepSounds;

/* Values kept for the whole class. */
typedef struct ParticleSystem { int id; } ParticleSystem;
typedef struct MobyArray { Moby *first; } MobyArray;
typedef struct MobyCount { int value; } MobyCount;

typedef struct ShockwaveTroupe ShockwaveTroupe;

extern int g_ParticleTextureHandles[];
extern ParticleSystem D_L03_00294CD0;
extern ParticleSystem D_L03_00294CD8;
extern MobyArray D_L03_003DC7B0;
extern MobyCount D_L03_003DC7B4;
extern ShockwaveTroupe D_L03_003DC790;
extern FootstepSounds D_L03_003D6628[3];
extern SOUND_ASSET_HANDLE D_L03_003D6CE8[];
extern const unsigned int D_L03_002D4DD0[];

extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zwrite, int colorKey, int alphaKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void ShockWave_Init__FP15ShockwaveTroupeUi(ShockwaveTroupe *troupe, unsigned int material);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *sounds, unsigned int bank, unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

void ArenaMaceGladiator_InitType__FP8MobyType(MobyType *type)
{
    D_L03_00294CD0.id = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(11, g_ParticleTextureHandles[35], 0, 0, 1, 1, 1);
    D_L03_003DC7B0.first = type->mobys;
    D_L03_003DC7B4.value = type->numMobys;
    D_L03_00294CD8.id = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[288], 0, 0, 1, 0, 1, 3, 5, 0));
    ShockWave_Init__FP15ShockwaveTroupeUi(&D_L03_003DC790, DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, g_ParticleTextureHandles[195], 0, 1, 0, 0, 0, 1, 2, 0));
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D6628[0], 0x6DBE0EA3, 0x38A6ED64);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D6628[1], 0x6DBE0EA3, 0x38A6ED64);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D6628[2], 0x6DBE0EA3, 0x51798081);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D6CE8, 0xBB077B6B, D_L03_002D4DD0, 1);
}
