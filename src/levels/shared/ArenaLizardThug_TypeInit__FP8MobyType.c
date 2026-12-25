/* ArenaLizardThug_TypeInit__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the thug's mesh groups for the level, registers its streak system and loads
 * the footstep sounds of its three forms.
 */

struct MobyType;

typedef struct FootstepSounds {
    char pad_000[0x240];
} FootstepSounds;

extern int G_levelId;
extern int LizardThugMeshGroup_Shiv;
extern int LizardThugMeshGroup_Molotov;
extern int D_L03_00350620;
extern int D_L03_00294B74;
extern FootstepSounds D_L03_003D5DE0[3];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *sounds, unsigned int bank, unsigned int form);

void ArenaLizardThug_TypeInit__FP8MobyType(struct MobyType *type)
{
    if (G_levelId == 21) {
        LizardThugMeshGroup_Shiv = 11;
        LizardThugMeshGroup_Molotov = 9;
    } else {
        LizardThugMeshGroup_Shiv = 2;
        LizardThugMeshGroup_Molotov = 3;
    }
    D_L03_00294B74 = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L03_00350620, 0, 0, 1, 0, 1, 3, 5, 0));
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D5DE0[0], 0x6DBE0EA3, 0x250A8150);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D5DE0[1], 0x6DBE0EA3, 0x250A8150);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D5DE0[2], 0x6DBE0EA3, 0x0E49420F);
}
