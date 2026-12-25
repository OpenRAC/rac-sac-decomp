/* func_0012AC58 -- 12 bytes.
 *
 * A function of the boot executable at 0x0012AC58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the on or off state of a sound track and returns it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2B28.c.
 */

typedef struct {
    unsigned char fields00[0x64];
    int playing;
} BinkSound;

int func_0012AC58(BinkSound *sound, int on)
{
    sound->playing = on;
    return sound->playing;
}
