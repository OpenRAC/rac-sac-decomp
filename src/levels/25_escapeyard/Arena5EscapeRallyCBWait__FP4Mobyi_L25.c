/* Arena5EscapeRallyCBWait__FP4Mobyi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of instigations for a limit of -1, otherwise whether that
 * number has passed the limit.
 */

typedef struct Moby Moby;

extern int D_L25_00299784;

int Arena5EscapeRallyCBWait__FP4Mobyi(Moby *moby, int limit)
{
    if (limit != -1) {
        return limit < D_L25_00299784;
    }
    return D_L25_00299784;
}
