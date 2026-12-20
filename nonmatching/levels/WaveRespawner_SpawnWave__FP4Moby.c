/* WaveRespawner_SpawnWave__FP4Moby -- 96 bytes. LEVEL18.REL 0x0DFCF8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 6 of 24 words differ.
 * The loop body and calls match, but the prologue saves the two
 * callee-saved registers in the opposite order, the loop counter and the
 * pointer are initialized in the opposite order, and the bound check is
 * signed in the attempt where retail uses an unsigned compare.
 * Register-save order and loop-counter type class.
 *
 * Clones the moby handles stored in the wave state block, up to eight of
 * them, stopping at the first null handle.
 *
 * Reopen with the loop counter declared unsigned, which would explain the
 * unsigned compare and may also change the initialization and save order.
 */
extern void LEVEL_CloneMoby__FP4Moby(void *moby);

void WaveRespawner_SpawnWave__FP4Moby(void *self)
{
    int i;
    void **p;
    char *state;

    state = *(char **)((char *)self + 0x54);
    if (*(void **)(state + 0x20) != 0) {
        i = 0;
        p = (void **)(state + 0x20);
        do {
            LEVEL_CloneMoby__FP4Moby(*p);
            i++;
            p++;
        } while (i < 8 && *p != 0);
    }
}
