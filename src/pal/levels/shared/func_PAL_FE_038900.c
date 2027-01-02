/* func_PAL_FE_038900 -- 32 bytes.
 *
 * One source for every placement of this function in the level modules.
 *
 * Returns the language that stands at a column and a row of the language screen.
 * Only the European release has this screen.
 */

extern int D_PAL_FE_000FC028[3][4];

int func_PAL_FE_038900(int column, int row)
{
    return D_PAL_FE_000FC028[row][column];
}
