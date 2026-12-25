/* func_0012ABD8 -- 8 bytes.
 *
 * A function of the boot executable at 0x0012ABD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Track callback for the end of a buffer fill. Does nothing and always returns
 * 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2AA8.c.
 */

typedef struct BinkSound BinkSound;

int func_0012ABD8(BinkSound *sound, unsigned int filled)
{
    return 0;
}
