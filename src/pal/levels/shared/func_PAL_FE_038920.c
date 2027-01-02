/* func_PAL_FE_038920 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules.
 *
 * Returns the number of the text that names the language at a column and a row
 * of the language screen. Only the European release has this screen.
 */

extern int G_Languages[12];
extern int func_PAL_FE_038900(int column, int row);

int func_PAL_FE_038920(int column, int row)
{
    int language = func_PAL_FE_038900(column, row);

    return G_Languages[language];
}
