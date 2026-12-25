/* Init__13IceShardsType -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of ice shards, creates the snow flake and snow dust
 * materials the first time it runs, registers a dust particle system for each
 * of them and looks up the two sounds. The parameter self is ignored.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ACTOR_Troupe ACTOR_Troupe;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

struct ACTOR_Troupe { char pad_00[0x20]; };
struct ACTOR_Type { char pad_00[0x20]; };

/* Set once the static material of the same rank below exists. */
extern int D_L15_003972A4;
extern int D_L15_003972A8;

/* The function's static materials; their retail names contain a dot, so they are
 * given as assembler names. */
extern unsigned int snowFlakeMat __asm__("_Q210EffectType23Init__13IceShardsType.0$snowFlakeMat");
extern unsigned int snowDustMat __asm__("_Q210EffectType23Init__13IceShardsType.1$snowDustMat");

extern ACTOR_Troupe D_L15_0039DE18;
extern const ACTOR_Type D_L15_0029B818;
extern int D_L15_00311E14;
extern int D_L15_00311A90;
extern int D_L15_0025A6F8;
extern int D_L15_0025A6FC;
extern SOUND_ASSET_HANDLE D_L15_0039B470[2];
extern const unsigned int D_L15_0029B840[2];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);

void Init__13IceShardsType(void *self)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L15_0039DE18, &D_L15_0029B818);

    if (!D_L15_003972A4) {
        snowFlakeMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L15_00311E14, 0, 0, 1, 1, 0, 3, 10, 0);
        D_L15_003972A4 = 1;
    }
    D_L15_0025A6F8 = DUST_RegisterParticleSystem__FUi(snowFlakeMat);

    if (!D_L15_003972A8) {
        snowDustMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L15_00311A90, 0, 0, 1, 1, 0, 3, 10, 0);
        D_L15_003972A8 = 1;
    }
    D_L15_0025A6FC = DUST_RegisterParticleSystem__FUi(snowDustMat);

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L15_0039B470, 0x6DBE0EA3, D_L15_0029B840, 2);
}
