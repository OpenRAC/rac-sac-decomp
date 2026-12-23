/* DestroyMoby__19CasinoGuard_Tangled -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the guard's moby. When the guard's actor flag at 0x46 is set,
 * the guard plays its fake-death path instead of being destroyed outright.
 */

extern void CasinoGuard_FakeDeath__FP4Moby(char *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(char *moby, int a, int b, int c);

void DestroyMoby__19CasinoGuard_Tangled(char *self)
{
    char *moby;

    moby = *(char **)(*(char **)(self + 0x4) + 0x10);
    if (*(unsigned char *)(*(char **)(moby + 0x54) + 0x46) != 0)
        CasinoGuard_FakeDeath__FP4Moby(moby);
    else
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
