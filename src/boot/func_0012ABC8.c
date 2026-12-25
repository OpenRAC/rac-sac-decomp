/* func_0012ABC8 -- 8 bytes.
 *
 * A function of the boot executable at 0x0012ABC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Track callback that reports that a sound track is not ready for more data.
 * Always returns 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2A98.c.
 */

typedef struct BinkSound BinkSound;

int func_0012ABC8(BinkSound *sound)
{
    return 0;
}
