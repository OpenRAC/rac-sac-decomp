/* func_0011C738 -- 624 bytes.
 *
 * A function of the boot executable at 0x0011C738; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a summary of the most recent frames of a movie. It closes the running
 * wait and decode time measurements, limits the wanted number of frames to the
 * length of the timing history and to the frames shown so far, and writes the
 * frame number and rate, the state of the read buffer, the data rate and, as
 * differences between two history entries, the time spent on each kind of work.
 */

typedef struct {
    unsigned char fields000[0x0c];
    unsigned int frame;                         /* 0x00c */
    unsigned int decoded_frame;                 /* 0x010 */
    unsigned int rate;                          /* 0x014 */
    unsigned int rate_divisor;                  /* 0x018 */
    unsigned char fields01c[0xd0];
    const unsigned int *frame_offsets;          /* 0x0ec */
    unsigned char fields0f0[0x48];
    volatile unsigned int read_capacity;        /* 0x138 */
    volatile unsigned int read_available;       /* 0x13c */
    unsigned char fields140[0x124];
    unsigned int wait_started;                  /* 0x264 */
    unsigned char fields268[0x0c];
    unsigned int decode_started;                /* 0x274 */
    unsigned int longest_decode;                /* 0x278 */
    unsigned int longest_decode_frame;          /* 0x27c */
    unsigned int second_longest_decode;         /* 0x280 */
    unsigned int second_longest_decode_frame;   /* 0x284 */
    unsigned char fields288[0x14];
    unsigned int total_wait;                    /* 0x29c */
    unsigned char fields2a0[4];
    unsigned int file_rate;                     /* 0x2a4 */
    unsigned int file_rate_divisor;             /* 0x2a8 */
    unsigned int history_count;                 /* 0x2ac */
    unsigned int history_index;                 /* 0x2b0 */
    unsigned int *history_start;                /* 0x2b4 */
    unsigned int *history_sound;                /* 0x2b8 */
    unsigned int *history_video;                /* 0x2bc */
    unsigned int *history_copy;                 /* 0x2c0 */
    unsigned int *history_read;                 /* 0x2c4 */
    unsigned int *history_idle;                 /* 0x2c8 */
    unsigned int *history_fill;                 /* 0x2cc */
} Bink;

typedef struct {
    unsigned int frame;                         /* 0x00 */
    unsigned int rate;                          /* 0x04 */
    unsigned int rate_divisor;                  /* 0x08 */
    unsigned int frames;                        /* 0x0c */
    unsigned int total_time;                    /* 0x10 */
    unsigned int video_time;                    /* 0x14 */
    unsigned int sound_time;                    /* 0x18 */
    unsigned int read_time;                     /* 0x1c */
    unsigned int idle_time;                     /* 0x20 */
    unsigned int fill_time;                     /* 0x24 */
    unsigned int copy_time;                     /* 0x28 */
    unsigned int read_capacity;                 /* 0x2c */
    unsigned int read_available;                /* 0x30 */
    unsigned int data_rate;                     /* 0x34 */
} BinkRecentTimes;

extern unsigned int func_00126F68(void);
extern unsigned int func_00128670(unsigned int, unsigned int, unsigned int);

void func_0011C738(Bink *bink, BinkRecentTimes *times, unsigned int frames)
{
    unsigned int now;
    unsigned int duration;
    unsigned int oldest;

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

    if (frames == 0 || frames >= bink->history_count)
        frames = bink->history_count - 1;
    if (frames > bink->frame) {
        frames = bink->frame - 1;
        if (frames == 0)
            frames = 1;
    }

    times->frame = bink->decoded_frame;
    times->rate = bink->rate;
    times->rate_divisor = bink->rate_divisor;
    times->read_capacity = bink->read_capacity;
    times->read_available = bink->read_available;
    times->data_rate = func_00128670(bink->frame_offsets[bink->frame] - bink->frame_offsets[bink->frame - frames],
                                     bink->file_rate, frames * bink->file_rate_divisor);

    oldest = frames + bink->history_index;
    if (oldest >= bink->history_count)
        oldest -= bink->history_count;
    times->frames = frames;
    times->total_time = bink->history_start[bink->history_index] - bink->history_start[oldest];
    if (times->total_time == 0)
        times->total_time = 1;
    times->video_time = bink->history_video[bink->history_index] - bink->history_video[oldest];
    times->sound_time = bink->history_sound[bink->history_index] - bink->history_sound[oldest];
    times->copy_time = bink->history_copy[bink->history_index] - bink->history_copy[oldest];
    times->read_time = bink->history_read[bink->history_index] - bink->history_read[oldest];
    times->idle_time = bink->history_idle[bink->history_index] - bink->history_idle[oldest];
    times->fill_time = bink->history_fill[bink->history_index] - bink->history_fill[oldest];
}
