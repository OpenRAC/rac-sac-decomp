/* Vaporize__22ChuuninFireballContentP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Detonates the chuunin fireball on the given moby, then destroys that moby.
 *
 * Adapted from rac-sac-decomp src/levels/10_carnival/DestroyMoby__34HenchbotCarnival_KnucklesKnockback.c.
 */

struct Moby;
struct ChuuninFireballContent;

extern void ChuuninFireball_Detonate__FP4Moby(struct Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);

void Vaporize__22ChuuninFireballContentP4Moby(struct ChuuninFireballContent *self, struct Moby *moby)
{
    ChuuninFireball_Detonate__FP4Moby(moby);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
