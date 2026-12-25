/* func_00113A98 -- 24 bytes.
 *
 * A function of the boot executable at 0x00113A98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes the next free entry of the table that func_00113A40 searches: returns
 * the number of entries in use and raises it by one.
 */

extern unsigned int D_001B1AB0; /* number of entries in use */

unsigned int func_00113A98(void)
{
    return D_001B1AB0++;
}
