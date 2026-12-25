/* func_0011C510 -- 552 bytes.
 *
 * A function of the boot executable at 0x0011C510; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a summary of the playback of a movie: sizes, rates, frame counts, the
 * times spent in each part of the player, the slowest frames, the data rates and
 * the memory use. Before that it closes the time measurements that are still
 * running. Does nothing when either pointer is null.
 *
 * The field at 0x6c is written twice, first from 0x238 and at the end from 0x130;
 * the retail code does the same. The memory use is added to its field, which was
 * just cleared, as in the retail code.
 */

typedef struct {
    unsigned int width;                         /* 0x000 */
    unsigned int height;                        /* 0x004 */
    unsigned int frames;                        /* 0x008 */
    unsigned int frame;                         /* 0x00c */
    unsigned char fields010[4];
    unsigned int rate;                          /* 0x014 */
    unsigned int rate_divisor;                  /* 0x018 */
    unsigned char fields01c[0x0c];
    unsigned int file_size;                     /* 0x028 */
    unsigned char fields02c[0xa8];
    unsigned int highest_rate;                  /* 0x0d4 */
    unsigned int highest_rate_frame;            /* 0x0d8 */
    unsigned char fields0dc[0x10];
    const unsigned int *frame_offsets;          /* 0x0ec */
    unsigned char fields0f0[0x28];
    unsigned int bytes_read;                    /* 0x118 */
    unsigned char fields11c[4];
    unsigned int total_time;                    /* 0x120 */
    unsigned int read_time;                     /* 0x124 */
    unsigned int idle_time;                     /* 0x128 */
    unsigned int fill_time;                     /* 0x12c */
    unsigned int buffer_size;                   /* 0x130 */
    unsigned int buffer_used;                   /* 0x134 */
    unsigned char fields138[0x100];
    unsigned int io_memory;                     /* 0x238 */
    unsigned char fields23c[0x1c];
    unsigned int played_frames;                 /* 0x258 */
    unsigned int first_decode_time;             /* 0x25c */
    unsigned char fields260[4];
    unsigned int wait_started;                  /* 0x264 */
    unsigned char fields268[0x0c];
    unsigned int decode_started;                /* 0x274 */
    unsigned int longest_decode;                /* 0x278 */
    unsigned int longest_decode_frame;          /* 0x27c */
    unsigned int second_longest_decode;         /* 0x280 */
    unsigned int second_longest_decode_frame;   /* 0x284 */
    unsigned char fields288[8];
    unsigned int memory;                        /* 0x290 */
    unsigned int video_time;                    /* 0x294 */
    unsigned int sound_time;                    /* 0x298 */
    unsigned int copy_time;                     /* 0x29c */
    unsigned int open_time;                     /* 0x2a0 */
    unsigned int file_rate;                     /* 0x2a4 */
    unsigned int file_rate_divisor;             /* 0x2a8 */
    unsigned char fields2ac[0x40];
    unsigned int sound_restarts;                /* 0x2ec */
    unsigned char fields2f0[0x0c];
    unsigned int skipped_copies;                /* 0x2fc */
} Bink;

typedef struct {
    unsigned int width;                         /* 0x00 */
    unsigned int height;                        /* 0x04 */
    unsigned int total_time;                    /* 0x08 */
    unsigned int file_rate;                     /* 0x0c */
    unsigned int file_rate_divisor;             /* 0x10 */
    unsigned int rate;                          /* 0x14 */
    unsigned int rate_divisor;                  /* 0x18 */
    unsigned int open_time;                     /* 0x1c */
    unsigned int frames;                        /* 0x20 */
    unsigned int played_frames;                 /* 0x24 */
    unsigned int field_28;
    unsigned int skipped_copies;                /* 0x2c */
    unsigned int sound_restarts;                /* 0x30 */
    unsigned int copy_time;                     /* 0x34 */
    unsigned int read_time;                     /* 0x38 */
    unsigned int video_time;                    /* 0x3c */
    unsigned int sound_time;                    /* 0x40 */
    unsigned int idle_time;                     /* 0x44 */
    unsigned int fill_time;                     /* 0x48 */
    unsigned int read_rate;                     /* 0x4c */
    unsigned int longest_decode;                /* 0x50 */
    unsigned int second_longest_decode;         /* 0x54 */
    unsigned int longest_decode_frame;          /* 0x58 */
    unsigned int second_longest_decode_frame;   /* 0x5c */
    unsigned int data_rate;                     /* 0x60 */
    unsigned int frame_size;                    /* 0x64 */
    unsigned int memory;                        /* 0x68 */
    unsigned int io_memory;                     /* 0x6c */
    unsigned int io_used;                       /* 0x70 */
    unsigned int highest_rate;                  /* 0x74 */
    unsigned int highest_rate_frame;            /* 0x78 */
} BinkSummary;

extern unsigned int func_00126F68(void);
extern void func_001278F8(void *target, int value, unsigned int bytes);
extern unsigned int func_00128670(unsigned int, unsigned int, unsigned int);

void func_0011C510(Bink *bink, BinkSummary *summary)
{
    unsigned int now, duration, bytes;

    if (bink && summary) {
        now = func_00126F68();
        if (bink->wait_started) {
            bink->copy_time += now - bink->wait_started;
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

        func_001278F8(summary, 0, sizeof(*summary));
        summary->rate = bink->rate;
        summary->rate_divisor = bink->rate_divisor;
        summary->skipped_copies = bink->skipped_copies;
        summary->sound_restarts = bink->sound_restarts;
        summary->file_rate = bink->file_rate;
        summary->file_rate_divisor = bink->file_rate_divisor;
        summary->frames = bink->frames;
        summary->played_frames = bink->played_frames;
        summary->total_time = func_00126F68() - bink->first_decode_time;
        summary->open_time = bink->open_time;
        summary->sound_time = bink->sound_time;
        summary->video_time = bink->video_time;
        summary->copy_time = bink->copy_time;
        summary->memory += bink->memory;
        summary->io_memory = bink->io_memory;
        summary->read_rate = func_00128670(bink->bytes_read, 1000, bink->total_time + 1);
        summary->read_time = bink->read_time;
        summary->idle_time = bink->idle_time;
        summary->fill_time = bink->fill_time;
        bytes = bink->file_size - (bink->frame_offsets[0] & ~1);
        summary->data_rate = func_00128670(bytes, bink->file_rate, bink->file_rate_divisor * bink->frames);
        summary->frame_size = bytes / bink->frames;
        summary->highest_rate = bink->highest_rate;
        summary->highest_rate_frame = bink->highest_rate_frame + 1;
        summary->width = bink->width;
        summary->height = bink->height;
        summary->longest_decode = bink->longest_decode;
        summary->second_longest_decode = bink->second_longest_decode;
        summary->longest_decode_frame = bink->longest_decode_frame;
        summary->second_longest_decode_frame = bink->second_longest_decode_frame;
        summary->io_memory = bink->buffer_size;
        summary->io_used = bink->buffer_used;
    }
}
