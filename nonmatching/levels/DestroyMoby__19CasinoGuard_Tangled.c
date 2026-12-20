/* DestroyMoby__19CasinoGuard_Tangled -- 72 bytes. LEVEL13.REL 0x0C2240 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x24; 1 of 18 words differ.
 * The compiled code loads the constant 1 a second time into the delay slot
 * of the fake-death call, although the argument register was already set in
 * the branch delay slot; the retail leaves a no-op there. All other words
 * match. Mismatch class: delay-slot scheduling.
 *
 * Destroys the guard's moby: if a flag byte on the guard's actor data is
 * set, it calls the fake-death routine with a flag of 1, otherwise it
 * destroys the moby outright.
 *
 * Reopen with the fake-death flag argument arriving through a differently
 * typed prototype parameter (a char or bool), so the scheduler no longer
 * treats the load as a fillable duplicate, since shared-flag and
 * early-return forms were already worse.
 */
/* DestroyMoby__19CasinoGuard_Tangled -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the guard's moby. When the guard's actor flag at 0x46 is set,
 * the guard plays its fake-death path instead of being destroyed outright.
 */

extern void CasinoGuard_FakeDeath__FP4Moby(char *moby, int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(char *moby, int a, int b, int c);

void DestroyMoby__19CasinoGuard_Tangled(char *self)
{
    char *moby;

    moby = *(char **)(*(char **)(self + 0x4) + 0x10);
    if (*(unsigned char *)(*(char **)(moby + 0x54) + 0x46) != 0)
        CasinoGuard_FakeDeath__FP4Moby(moby, 1);
    else
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
