/* func_00129688 -- 16 bytes.
 *
 * A function of the boot executable at 0x00129688; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rounds the size wanted for the read buffer of a Bink movie up to a whole
 * number of 4096-byte blocks and returns it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB19C8.c.
 */

typedef struct BinkIo BinkIo;

unsigned int func_00129688(BinkIo *io, unsigned int size)
{
    return (size + 4095) / 4096 * 4096;
}
