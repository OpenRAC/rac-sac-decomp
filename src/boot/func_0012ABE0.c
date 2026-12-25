/* func_0012ABE0 -- 56 bytes.
 *
 * A function of the boot executable at 0x0012ABE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Limits a volume to 0xFFFF, stores it in the track and recomputes the two
 * mixing gains with the current pan position.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2AB0.c.
 */

typedef struct {
    unsigned int initial_step;
    unsigned int whole_step;
    unsigned int fraction_even;
    unsigned int fraction;
    unsigned int volume[2];
    unsigned int flags;
} MixInfo;

typedef struct {
    unsigned char fields00[0x7C];
    int volume;
    int pan;
    unsigned char fields84[8];
    MixInfo mix;
} BinkSound;

extern void func_00133090(MixInfo *mix, unsigned int gain, unsigned int position);

void func_0012ABE0(BinkSound *sound, int volume)
{
    if (volume > 0xFFFF)
        volume = 0xFFFF;
    sound->volume = volume;
    func_00133090(&sound->mix, volume, sound->pan);
}
