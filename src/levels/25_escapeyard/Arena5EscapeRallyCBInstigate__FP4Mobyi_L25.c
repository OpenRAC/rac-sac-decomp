/* Arena5EscapeRallyCBInstigate__FP4Mobyi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts one more instigation. For a limit of -1 it returns the count before it,
 * otherwise whether the new count has passed the limit.
 */

typedef struct Moby Moby;

extern int D_L25_00299784;

int Arena5EscapeRallyCBInstigate__FP4Mobyi(Moby *moby, int limit)
{
    int previous = D_L25_00299784++;

    if (limit != -1) {
        return limit < D_L25_00299784;
    }
    return previous;
}
