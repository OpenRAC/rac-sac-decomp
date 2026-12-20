/* GCS_GetWaveRewardIndex__Fii -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the reward table entry for a wave plus an offset, or -1 for a negative wave.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F7140.c.
 */
typedef struct { unsigned char pad[0x419C]; unsigned short *tbl; unsigned char rest[0x40000 - 0x419C - 4]; } Chunk;
extern Chunk g_gcs[];

int GCS_GetWaveRewardIndex__Fii(int index, int extra)
{
    if (index < 0) return -1;
    return g_gcs[1].tbl[index] + extra;
}
