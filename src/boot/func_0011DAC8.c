/* func_0011DAC8 -- 40 bytes.
 *
 * A function of the boot executable at 0x0011DAC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the decoded sound of a movie on to its output devices when the movie
 * has sound tracks.
 */

typedef struct {
    unsigned char fields00[0x2e8];
    unsigned int track_count;
} Bink;

extern void func_00119488(Bink *bink);

void func_0011DAC8(Bink *bink)
{
    if (bink->track_count)
        func_00119488(bink);
}
