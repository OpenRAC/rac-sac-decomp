/* KillEffect__9IceShardsP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the ice shard effect as killed, clears its timer, and destroys its owned
 * moby when one is set.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_11F430.c.
 */

struct Moby;

struct IceShards {
    char pad0[0x1C];
    int i_1c;              /* 0x1C */
    int i_20;              /* 0x20 */
    struct Moby *p24;            /* 0x24 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);

void KillEffect__9IceShardsP4Moby(struct IceShards *self, struct Moby *moby)
{
    struct Moby *p;

    self->i_1c = 1;
    p = self->p24;
    self->i_20 = 0;
    if (p != 0) {
        MOBY_DestroyMoby__FP4MobybN21(p, 1, 1, 1);
        self->p24 = 0;
    }
}
