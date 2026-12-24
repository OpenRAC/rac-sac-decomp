/* func_0011C398 -- 376 bytes.
 *
 * A function of the boot executable at 0x0011C398; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Pauses or resumes a movie. It closes the running wait and decode time
 * measurements, remembers how far the movie clock had advanced when the pause
 * begins, forwards the state to every sound track and restores the clock when
 * the movie resumes. It returns the new pause state, or 0 for a null movie.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkPause.c.
 */

typedef struct BinkSound BinkSound;

struct BinkSound {
    unsigned char fields00[0x14];
    int (*set_paused)(BinkSound *, int);
    unsigned char fields18[0x164];
};

typedef struct {
    unsigned char fields00[0x0c];
    unsigned int frame;
    unsigned char fields10[0xcc];
    int paused;
    unsigned char fieldse0[0x178];
    unsigned int timing_frame;
    unsigned char fields25c[8];
    unsigned int wait_started;
    unsigned int timeline_start;
    unsigned char fields26c[8];
    unsigned int decode_started;
    unsigned int longest_decode;
    unsigned int longest_decode_frame;
    unsigned int second_longest_decode;
    unsigned int second_longest_decode_frame;
    unsigned char fields288[0x14];
    unsigned int total_wait;
    unsigned char fields2a0[0x48];
    unsigned int track_count;
    unsigned char fields2ec[4];
    BinkSound *tracks;
    unsigned char fields2f4[0x3c];
    unsigned int timing_counter;
} Bink;

extern unsigned int func_00126F68(void);
extern void func_00119488(Bink *bink);

int func_0011C398(Bink *bink, int pause)
{
    unsigned int now;
    unsigned int duration;
    unsigned int i;
    int resume = 0;

    if (!bink)
        return 0;

    now = func_00126F68();
    if (bink->wait_started) {
        bink->total_wait += now - bink->wait_started;
        bink->wait_started = 0;
    }
    if (bink->decode_started) {
        duration = now - bink->decode_started;
        bink->decode_started = 0;
        if (duration > bink->longest_decode) {
            bink->second_longest_decode = bink->longest_decode;
            bink->second_longest_decode_frame = bink->longest_decode_frame;
            bink->longest_decode = duration;
            bink->longest_decode_frame = bink->frame;
        } else if (duration > bink->second_longest_decode) {
            bink->second_longest_decode = duration;
            bink->second_longest_decode_frame = bink->frame;
        }
    }

    if (!pause)
        resume = bink->paused != 0;
    else if (!bink->paused)
        bink->timing_counter = now - bink->timeline_start;
    bink->paused = pause;

    for (i = 0; i < bink->track_count; i++)
        bink->tracks[i].set_paused(&bink->tracks[i], pause);
    if (bink->timing_frame && bink->track_count)
        func_00119488(bink);
    if (resume)
        bink->timeline_start = func_00126F68() - bink->timing_counter;
    return bink->paused;
}
