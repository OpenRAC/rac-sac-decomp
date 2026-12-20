/* FoamMissileLauncher_Term__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys each non-null moby handle in the launcher's three-slot list and
 * clears the slot.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_1C78B8.c.
 */
extern void MOBY_DestroyMoby__FP4MobybN21(void *moby, int a, int b, int c);

void FoamMissileLauncher_Term__FP4Moby(char *self)
{
    int *s0;
    unsigned int i;
    int v;

    i = 0;
    s0 = *(int **)(self + 0x58);
    do {
        v = *s0;
        i = i + 1;
        if (v != 0) {
            MOBY_DestroyMoby__FP4MobybN21((void *)v, 1, 1, 1);
            *s0 = 0;
        }
        s0 = s0 + 1;
    } while (i < 3);
}
