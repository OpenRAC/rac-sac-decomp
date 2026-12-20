/* DropshipHenchbot_Explode__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the explosion effect at the moby's offset 0x30, then destroys the moby.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Vaporize__22ChuuninFireballContentP4Moby.c.
 */

struct Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, void *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);

void DropshipHenchbot_Explode__FP4Moby(struct Moby *moby)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, (unsigned char *)moby + 0x30);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
