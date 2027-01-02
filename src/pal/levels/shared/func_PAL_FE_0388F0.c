/* func_PAL_FE_0388F0 -- 16 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives the number of the flag at a place of the language choice screen, which only
 * the European release has: the flags are counted from 1, four in a row.
 */

#define COLUMNS 4

unsigned int func_PAL_FE_0388F0(int column, int row)
{
    return row * COLUMNS + column + 1;
}
