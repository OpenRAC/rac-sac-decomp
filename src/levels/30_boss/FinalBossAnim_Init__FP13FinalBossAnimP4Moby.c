/* FinalBossAnim_Init__FP13FinalBossAnimP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the animation state of the final boss and attaches its secondary animation.
 */

struct Moby;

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

void FinalBossAnim_Init__FP13FinalBossAnimP4Moby(FinalBossAnim *self, struct Moby *moby)
{
    self->bone = 0;
    self->anim = 0;
    self->secondaryAnim = 0xFFFFFFFF;
    ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(moby, &self->secondary, 0);
    ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(moby, &self->secondary);
}
