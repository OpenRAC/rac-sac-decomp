/* func_00126DD0 -- 64 bytes.
 *
 * A function of the boot executable at 0x00126DD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the state of a sound record to 2 and returns 1 when the state is 1 or
 * 2. Returns 0 for any other state or a null pointer. The retail code also
 * stores 2 when the state is already 2.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPStartSound.c.
 */

struct iop_sound {
    int pad_0[3];
    volatile int state;
};

int func_00126DD0(struct iop_sound *snd)
{
    if (snd != 0) {
        if (snd->state == 1 || snd->state == 2) {
            snd->state = 2;
            return 1;
        }
    }
    return 0;
}
