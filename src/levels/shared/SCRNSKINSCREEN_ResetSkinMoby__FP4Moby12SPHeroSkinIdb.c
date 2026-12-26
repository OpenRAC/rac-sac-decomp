/* SCRNSKINSCREEN_ResetSkinMoby__FP4Moby12SPHeroSkinIdb -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the animation of the skin preview object and starts loading a skin for
 * it; a skin that is ready at once is applied when asked.
 */

typedef struct GDE_AnimationHeader GDE_AnimationHeader;
typedef struct GDE_SkeletonInfo GDE_SkeletonInfo;
typedef struct { char pad_00[0x20]; } ANIM_Instance;

typedef struct {
    char pad_00[0x08];
    GDE_AnimationHeader *anims;  /* 0x08 */
    char pad_0C[0x28];
} MobyForm;

typedef struct {
    char pad_00[0x04];
    MobyForm *forms;             /* 0x04 */
} MobyType;

typedef struct {
    char pad_00[0x48];
    ANIM_Instance anim[2];       /* 0x48 */
} MobyAnim;

typedef struct {
    char pad_00[0x40];
    MobyType *type;              /* 0x40 */
    unsigned char form;          /* 0x44 */
    char pad_45[3];
    MobyAnim *anim;              /* 0x48 */
} Moby;

extern unsigned char D_L01_00264FE0;
extern void ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(const GDE_AnimationHeader *anims, unsigned int index, GDE_SkeletonInfo **skeleton, ANIM_Instance *instance);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb(int skin, int async);
extern void HEROSKIN_EndLoadSinglePlayerSkin__Fv(void);
extern void HEROSKIN_ResetMobyWithNewSkeleton__FP4Moby(Moby *moby);

void SCRNSKINSCREEN_ResetSkinMoby__FP4Moby12SPHeroSkinIdb(Moby *moby, int skin, int apply)
{
    MobyForm *form = &moby->type->forms[moby->form];
    GDE_AnimationHeader *anims = form->anims;
    MobyAnim *anim = moby->anim;

    ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(anims, -1, 0, &anim->anim[0]);
    ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(anims, -1, 0, &anim->anim[1]);
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 0, 0.0f);
    if (HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb(skin, 1) == 1) {
        HEROSKIN_EndLoadSinglePlayerSkin__Fv();
        if (apply)
            HEROSKIN_ResetMobyWithNewSkeleton__FP4Moby(moby);
    }
    D_L01_00264FE0 = 1;
}
