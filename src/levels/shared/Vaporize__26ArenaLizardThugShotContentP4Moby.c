/* Vaporize__26ArenaLizardThugShotContentP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Vaporize__22ChuuninFireballContentP4Moby.c.
 *
 * Emits the vaporize effect at the moby's position, then destroys the moby.
 */

struct Moby;
struct ArenaLizardThugShotContent;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int, void *);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);

void Vaporize__26ArenaLizardThugShotContentP4Moby(struct ArenaLizardThugShotContent *self, struct Moby *moby)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2D, (unsigned char *)moby + 0x30);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
