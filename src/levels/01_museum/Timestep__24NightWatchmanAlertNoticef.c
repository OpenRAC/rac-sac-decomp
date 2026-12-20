/* Timestep__24NightWatchmanAlertNoticef -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the alert notice only while its controlling flag is clear.
 */

struct NightWatchmanInner {
    unsigned char pad00[0x44];
    unsigned char flag;         /* 0x44 */
};

struct NightWatchmanCtx {
    unsigned char pad00[0x54];
    struct NightWatchmanInner *inner;   /* 0x54 */
};

struct NightWatchmanOwner {
    unsigned char pad00[0x10];
    struct NightWatchmanCtx *ctx;       /* 0x10 */
};

struct NightWatchmanAlertNotice {
    unsigned char pad00[0x4];
    struct NightWatchmanOwner *owner;   /* 0x04 */
};

extern void Timestep__11AlertNoticef(void *self, float dt);

void Timestep__24NightWatchmanAlertNoticef(struct NightWatchmanAlertNotice *self, float dt)
{
    if (self->owner->ctx->inner->flag == 0)
        Timestep__11AlertNoticef(self, dt);
}
