/* Update__8PostJumpf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets flag bit 0x2 on the owner's clank and runs its on-ground update.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/End__18NinjaEnterSkylight.c.
 */

struct PostJumpClank {
    char pad_00[0x264];
    int flags;                  /* 0x264 */
};

struct PostJumpOwner {
    char pad_00[0x10];
    struct PostJumpClank *clank; /* 0x10 */
};

struct PostJumpState {
    char pad_00[0x4];
    struct PostJumpOwner *owner; /* 0x4 */
};

extern void CLANK_UpdateOnGround__FP5CLANK(struct PostJumpClank *clank);

void Update__8PostJumpf(struct PostJumpState *self)
{
    struct PostJumpOwner *owner = self->owner;
    struct PostJumpClank *clank = owner->clank;

    clank->flags |= 0x2;
    CLANK_UpdateOnGround__FP5CLANK(clank);
}
