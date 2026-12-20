/* MOBY_DestroyMobyCompletely__FP4Mobyb -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a moby with every option enabled, then runs the final teardown
 * when either of the two state bits at offset 0x64 is still set.
 */

struct Moby {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *self, int a, int b, int c);
extern void MOBY_DestroyMobyFinal__FP4Mobyb(struct Moby *self, int final);

void MOBY_DestroyMobyCompletely__FP4Mobyb(struct Moby *self, int final)
{
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    if (self->flags & 6) {
        MOBY_DestroyMobyFinal__FP4Mobyb(self, final);
    }
}
