/* func_L25_0C1FF8 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of enemy waves of the arena, limited to six.
 */

typedef struct Moby Moby;

extern unsigned int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *moby);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}
static __inline__ unsigned int AtMost(unsigned int limit, unsigned int count)
{
    return *Min(&limit, &count);
}

unsigned int func_L25_0C1FF8(Moby *moby)
{
    return AtMost(6, ArenaWave_GetEnemyWaveCount__FP4Moby(moby));
}
