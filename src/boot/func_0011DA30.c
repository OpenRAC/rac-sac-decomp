/* func_0011DA30 -- 152 bytes.
 *
 * A function of the boot executable at 0x0011DA30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the playing sound track of a movie that has the given track number and
 * passes three values to the callback at offset 0x24 of that track.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/BinkSetVolume.c.
 */

typedef struct BinkSound BinkSound;

struct BinkSound {
    unsigned char reserved00[0x24];
    void (*callback_24)(BinkSound *sound, int value0, int value1, int value2);
    unsigned char reserved28[0x154];
};

typedef struct Bink {
    unsigned char reserved00[0x244];
    int *playing;
    unsigned char reserved248[8];
    int *track_ids;
    unsigned char reserved254[0x94];
    int playing_count;
    unsigned char reserved2ec[4];
    BinkSound *sounds;
} Bink;

static __inline__ int FindPlayingTrack(Bink *bink, unsigned int track_id)
{
    int i;

    for (i = 0; i < bink->playing_count; i++) {
        if (bink->track_ids[bink->playing[i]] == track_id)
            return i;
    }
    return -1;
}

void func_0011DA30(Bink *bink, unsigned int track_id, int value0, int value1, int value2)
{
    if (bink && bink->playing_count) {
        int track = FindPlayingTrack(bink, track_id);

        if (track != -1) {
            if (bink->sounds[track].callback_24)
                bink->sounds[track].callback_24(&bink->sounds[track], value0, value1, value2);
        }
    }
}
