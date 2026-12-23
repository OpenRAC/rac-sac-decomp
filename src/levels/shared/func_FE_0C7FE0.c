/* func_FE_0C7FE0 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns an address of the 0x70000000 segment into its offset with the top bit
 * set; other addresses are returned unchanged.
 */

unsigned int func_FE_0C7FE0(unsigned int addr)
{
    if ((addr >> 28) == 7) {
        addr &= 0x0FFFFFFF;
        addr |= 0x80000000;
    }
    return addr;
}
