/* func_0012AC68 -- 12 bytes.
 *
 * A function of the boot executable at 0x0012AC68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the pause state of a sound track and returns it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2B38.c.
 */

typedef struct {
    unsigned char fields00[0x88];
    int paused;
} BinkSound;

int func_0012AC68(BinkSound *sound, int pause)
{
    sound->paused = pause;
    return sound->paused;
}
