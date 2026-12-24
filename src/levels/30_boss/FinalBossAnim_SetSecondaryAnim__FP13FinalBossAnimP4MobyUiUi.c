/* FinalBossAnim_SetSecondaryAnim__FP13FinalBossAnimP4MobyUiUi -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays a secondary animation on the final boss, moving it to another bone first
 * when the bone changes. Both branches of the last test make the same call, as in
 * the retail.
 */

typedef struct GDE_Animation {
    char pad_00[0x40];
} GDE_Animation;

typedef struct AnimationSet {
    GDE_Animation *animations;              /* 0x00 */
} AnimationSet;

typedef struct ANIM_Instance {
    char pad_00[0x44];
    AnimationSet *set;                      /* 0x44 */
} ANIM_Instance;

typedef struct MobyAnim {
    char pad_00[0x88];
    ANIM_Instance instance;                 /* 0x88 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                         /* 0x48 */
} Moby;

typedef struct ANIM_Secondary {
    int field_00;                           /* 0x00 */
} ANIM_Secondary;

typedef struct FinalBossAnim {
    unsigned int bone;                      /* 0x00 */
    unsigned int anim;                      /* 0x04 */
    unsigned int secondaryAnim;             /* 0x08 */
    ANIM_Secondary secondary;               /* 0x0C */
} FinalBossAnim;

extern void ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(struct Moby *moby, ANIM_Secondary *secondary, unsigned int bone);
extern void ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(struct Moby *moby, ANIM_Secondary *secondary);
extern void ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary(Moby *moby, ANIM_Secondary *secondary);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(GDE_Animation *animation, ANIM_Instance *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *moby, ANIM_Secondary *secondary, unsigned int anim, float time, float blend);

void FinalBossAnim_SetSecondaryAnim__FP13FinalBossAnimP4MobyUiUi(FinalBossAnim *self, Moby *moby, unsigned int anim, unsigned int bone)
{
    if (bone != self->bone) {
        self->bone = bone;
        ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary(moby, &self->secondary);
        ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(moby, &self->secondary, self->bone);
        ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(moby, &self->secondary);
    }
    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(
        &moby->anim->instance.set->animations[anim], &moby->anim->instance);
    if (self->secondaryAnim == 0xFFFFFFFF) {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &self->secondary, anim, 0.0f, 0.0f);
    } else {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &self->secondary, anim, 0.0f, 0.0f);
    }
    self->secondaryAnim = anim;
}
