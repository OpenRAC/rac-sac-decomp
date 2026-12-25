/* func_0012ABD0 -- 8 bytes.
 *
 * A function of the boot executable at 0x0012ABD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Track callback that refuses to hand out a sound buffer. Always returns 0 and
 * leaves both output values alone.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2AA0.c.
 */

typedef struct BinkSound BinkSound;

int func_0012ABD0(BinkSound *sound, unsigned char **buffer, unsigned int *size)
{
    return 0;
}
