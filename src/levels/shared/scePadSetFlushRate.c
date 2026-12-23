/* scePadSetFlushRate -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the flush rate. Accepts 0 or a value from 16675 to 66667 and returns 0
 * for any other.
 */

extern unsigned int D_FE_0010A854;

int scePadSetFlushRate(unsigned int rate)
{
    if ((rate < 16675 || rate > 66667) && rate != 0) {
        return 0;
    }
    D_FE_0010A854 = rate;
    return 1;
}
