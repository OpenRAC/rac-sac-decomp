/* GCS_CommitRewards__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Truncates a stored float reward counter to an int; when it is positive,
 * grants that score and subtracts the granted amount from the counter.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F7198.c.
 */

extern char g_gcs[];
extern void GCS_GrantScore__Fi(int n);

void GCS_CommitRewards__Fv(void)
{
    char *t;
    char *s;
    int n;

    t = g_gcs;
    s = t + 0x40000;
    n = (int)*(float *)(s + 0x4174);
    if (n > 0) {
        GCS_GrantScore__Fi(n);
        *(float *)(s + 0x4174) = *(float *)(s + 0x4174) - (float)n;
    }
}
