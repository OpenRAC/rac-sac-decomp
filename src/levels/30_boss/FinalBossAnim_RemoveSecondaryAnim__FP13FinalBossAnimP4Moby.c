/* FinalBossAnim_RemoveSecondaryAnim__FP13FinalBossAnimP4Moby -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the secondary animation of the final boss when it has one. The
 * field is tested before it is cleared, as in the retail.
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

void FinalBossAnim_RemoveSecondaryAnim__FP13FinalBossAnimP4Moby(FinalBossAnim *self, struct Moby *moby)
{
    if (self->secondaryAnim != 0xFFFFFFFF) {
        self->secondaryAnim = 0xFFFFFFFF;
    }
}
