/* func_0011D900 -- 148 bytes.
 *
 * A function of the boot executable at 0x0011D900; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the playing sound track of a movie that has the given track number
 * and passes the volume to the volume callback of that track.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkSetVolume.c.
 */
typedef struct BinkSound BinkSound;

struct BinkSound {
    unsigned char reserved00[0x10];
    void (*set_volume)(BinkSound *sound, int volume);
    unsigned char reserved14[0x168];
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

void func_0011D900(Bink *bink, unsigned int track_id, int volume)
{
    if (bink && bink->playing_count) {
        int track = FindPlayingTrack(bink, track_id);

        if (track != -1) {
            if (bink->sounds[track].set_volume)
                bink->sounds[track].set_volume(&bink->sounds[track], volume);
        }
    }
}
