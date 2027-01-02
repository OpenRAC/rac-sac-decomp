/* Arena4_SnapshotRachet__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a 100-frame snapshot and counts it. Returns 0 while one is running and
 * fewer than three have been taken, 1 when a new one starts.
 */

extern int D_L21_0028D1A4;
extern unsigned int D_L21_0028D1A8;

int Arena4_SnapshotRachet__Fv(void)
{
    if (D_L21_0028D1A4 != 0 && D_L21_0028D1A8 < 3) {
        return 0;
    }
    D_L21_0028D1A4 = 100;
    D_L21_0028D1A8++;
    return 1;
}
