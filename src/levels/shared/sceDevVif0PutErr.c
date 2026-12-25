/* sceDevVif0PutErr -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the three error mask bits of the first vector interface and returns them.
 */

unsigned int sceDevVif0PutErr(int interrupt, int tag, int code)
{
    unsigned int mask = interrupt | (tag << 1) | (code << 2);

    *(volatile unsigned int *)0x10003820 = mask;
    return mask;
}
