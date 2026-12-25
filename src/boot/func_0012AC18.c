/* func_0012AC18 -- 60 bytes.
 *
 * A function of the boot executable at 0x0012AC18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Limits a pan position to 0x10000, stores it in the track and recomputes the
 * two mixing gains with the current volume.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2AE8.c.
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

void func_0012AC18(BinkSound *sound, int pan)
{
    if (pan > 0x10000)
        pan = 0x10000;
    sound->pan = pan;
    func_00133090(&sound->mix, sound->volume, pan);
}
