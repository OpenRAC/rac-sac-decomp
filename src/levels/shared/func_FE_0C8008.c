/* func_FE_0C8008 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a block of memory byte by byte.
 */

void func_FE_0C8008(char *p, int size)
{
    while (size--) {
        *p++ = 0;
    }
}
