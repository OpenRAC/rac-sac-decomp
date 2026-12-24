/* BoltThief_AnimIsFiring__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bolt thief plays one of its four firing animations.
 */

typedef struct Moby Moby;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

int BoltThief_AnimIsFiring__FP4Moby(Moby *self)
{
    int anim = MOBY_GetMobyAnim__FPC4Moby(self);

    return anim >= 14 && anim <= 17;
}
