/* BoltThief_DestroyMoby__FP4Mobyb -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the bolt thief moby, exploding it first when the flag is set.
 *
 * Adapted from rac5-sm-decomp src/boot/MCPFONT_FontStringPixelLength__FPCc.c.
 */

struct Moby;

extern void BoltThief_Explode__FP4Moby(struct Moby *self);
extern void BoltThief_Destroy__FP4MobybT1(struct Moby *self, int a, int b);

void BoltThief_DestroyMoby__FP4Mobyb(struct Moby *self, int explode)
{
    if (explode)
        BoltThief_Explode__FP4Moby(self);
    BoltThief_Destroy__FP4MobybT1(self, 0, 0);
}
