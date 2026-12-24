/* func_00133090 -- 160 bytes.
 *
 * A function of the boot executable at 0x00133090; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the two channel volumes of a mix record from a gain and a pan position
 * between 0 and 0x10000. When the first stored volume is at least 0x7FFF, the
 * gain is at most 0x8001 and the position is within one of the centre, it
 * clears flag 8 and keeps the volumes. Otherwise it stores the gain times each
 * share of the position, shifted down by 20 bits when flag 1 is set and by 12
 * bits when it is not, and sets flag 8.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/set_mix_volume.c.
 */

typedef struct {
    char pad_00[0x10];
    unsigned int volume[2]; /* 0x10 */
    unsigned int flags;     /* 0x18 */
} MixInfo;

void func_00133090(MixInfo *mix, unsigned int gain, unsigned int position)
{
    unsigned int shift;

    if (mix->volume[0] >= 0x7FFF && gain <= 0x8001 &&
        position >= 0x7FFF && position <= 0x8001) {
        mix->flags &= ~8u;
    } else {
        shift = (mix->flags & 1) ? 11 : 19;
        shift = 31 - shift;
        mix->volume[0] = (gain * (0x10000u - position)) >> shift;
        mix->volume[1] = (gain * position) >> shift;
        mix->flags |= 8;
    }
}
