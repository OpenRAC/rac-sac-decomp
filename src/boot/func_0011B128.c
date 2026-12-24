/* func_0011B128 -- 1552 bytes.
 *
 * A function of the boot executable at 0x0011B128; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Decodes the current frame of a movie once. It records the timing history,
 * decodes the audio blocks of the selected tracks into their ring buffers,
 * dropping the oldest samples when a ring is full, and then expands the
 * picture. Before the picture it gives the background reader time when its
 * buffer is less than three quarters full. Returns 1 after a read error and 0
 * otherwise.
 *
 * The volatile fields of the reader are shared with the completion handler of
 * its background reads, which runs at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkDoFrame.c.
 */

typedef struct BinkIo BinkIo;

struct BinkIo {
    unsigned char fields00[0x10];
    int (*idle)(BinkIo *);                      /* 0x10 */
    unsigned char fields14[0x0c];
    volatile unsigned int failed;               /* 0x20 */
    unsigned int synchronous;                   /* 0x24 */
    unsigned char fields28[4];
    volatile unsigned int working;              /* 0x2c */
    unsigned char fields30[4];
    unsigned int read_time;                     /* 0x34 */
    unsigned int idle_time;                     /* 0x38 */
    unsigned int fill_time;                     /* 0x3c */
    unsigned char fields40[8];
    volatile unsigned int capacity;             /* 0x48 */
    volatile unsigned int available;            /* 0x4c */
    unsigned char fields50[0xb4];
};

typedef struct BinkAudioDecoder BinkAudioDecoder;

typedef struct {
    unsigned char fields00[0x28];
    unsigned int capacity;                      /* 0x28 */
    unsigned char *start;                       /* 0x2c */
    unsigned char *end;                         /* 0x30 */
    unsigned char *write;                       /* 0x34 */
    unsigned char *read;                        /* 0x38 */
    BinkAudioDecoder *decoder;                  /* 0x3c */
    unsigned int buffered;                      /* 0x40 */
    unsigned char fields44[0x138];
} BinkSoundTrack;

typedef struct Bink {
    unsigned char fields000[0x0c];
    unsigned int frame;                         /* 0x00c */
    unsigned int decoded_frame;                 /* 0x010 */
    unsigned char fields014[8];
    unsigned int read_error;                    /* 0x01c */
    unsigned int open_flags;                    /* 0x020 */
    unsigned int file_flags;                    /* 0x024 */
    unsigned char fields028[0x8c];
    int copied_planes;                          /* 0x0b4 */
    void *planes;                               /* 0x0b8 */
    unsigned char *mask;                        /* 0x0bc */
    unsigned int mask_pitch;                    /* 0x0c0 */
    unsigned int mask_bytes;                    /* 0x0c4 */
    unsigned char fields0c8[8];
    int file_track_count;                       /* 0x0d0 */
    unsigned int min_io_size;                   /* 0x0d4 */
    unsigned char fields0d8[0x0c];
    unsigned char *frame_data;                  /* 0x0e4 */
    unsigned char *preloaded;                   /* 0x0e8 */
    const unsigned int *frame_offsets;          /* 0x0ec */
    BinkIo io;                                  /* 0x0f0 */
    unsigned char io_callback[0x40];            /* 0x1f4 */
    unsigned char fields234[0x10];
    int *selected_tracks;                       /* 0x244 */
    unsigned char fields248[0x10];
    unsigned int elapsed_frames;                /* 0x258 */
    unsigned int first_decode_time;             /* 0x25c */
    unsigned int decode_start_time;             /* 0x260 */
    unsigned int decode_end_time;               /* 0x264 */
    unsigned int timeline_start;                /* 0x268 */
    unsigned int timeline_frame;                /* 0x26c */
    unsigned char fields270[4];
    unsigned int time_before_decode;            /* 0x274 */
    unsigned char fields278[0x10];
    unsigned int sound_enabled;                 /* 0x288 */
    unsigned int video_enabled;                 /* 0x28c */
    unsigned char fields290[4];
    unsigned int video_time;                    /* 0x294 */
    unsigned int sound_time;                    /* 0x298 */
    unsigned int copy_time;                     /* 0x29c */
    unsigned char fields2a0[4];
    unsigned int rate;                          /* 0x2a4 */
    unsigned int rate_divisor;                  /* 0x2a8 */
    int history_count;                          /* 0x2ac */
    int history_index;                          /* 0x2b0 */
    unsigned int *history_start;                /* 0x2b4 */
    unsigned int *history_sound;                /* 0x2b8 */
    unsigned int *history_video;                /* 0x2bc */
    unsigned int *history_copy;                 /* 0x2c0 */
    unsigned int *history_read;                 /* 0x2c4 */
    unsigned int *history_idle;                 /* 0x2c8 */
    unsigned int *history_fill;                 /* 0x2cc */
    unsigned char fields2d0[4];
    unsigned int last_frame;                    /* 0x2d4 */
    unsigned char fields2d8[4];
    unsigned int restart_clock;                 /* 0x2dc */
    unsigned int changed_blocks;                /* 0x2e0 */
    unsigned char fields2e4[4];
    int track_count;                            /* 0x2e8 */
    unsigned char fields2ec[4];
    BinkSoundTrack *tracks;                     /* 0x2f0 */
    unsigned int request_skip;                  /* 0x2f4 */
    unsigned int skipped;                       /* 0x2f8 */
    unsigned char fields2fc[4];
    unsigned int expand_tables[0x0a];           /* 0x300 */
    unsigned int timeline_adjustment;           /* 0x328 */
    unsigned char fields32c[4];
    unsigned int timing_counter;                /* 0x330 */
    unsigned char fields334[0x0c];
    unsigned char sound_callback[0x40];         /* 0x340 */
} Bink;

extern int D_001B2D2C;
extern int D_001B2D30;
extern unsigned int func_00126F68(void);
extern unsigned int func_00128670(unsigned int, unsigned int, unsigned int);
extern int func_0011D4B0(Bink *, int);
extern void func_00119488(Bink *);
extern void func_00122000(int, void *);
extern int func_00121FF8(int, void *);
extern void func_00122010(int, void *);
extern void func_00122030(void);
extern void func_0012B840(BinkAudioDecoder *decoder, short **samples, unsigned int *bytes,
                                const unsigned char *input, const unsigned char **next_input);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_001270B0(void *, const void *, unsigned int);
extern void func_001278F8(void *, int, unsigned int);
extern unsigned int func_00121A38(void *, unsigned char *, unsigned int, const unsigned char *,
                               unsigned int, void *, unsigned int, unsigned int);

static __inline__ void LockedAdd(unsigned int *value, int amount)
{
    int enabled = func_0019A4F0();

    *value += amount;
    if (enabled)
        func_0019A540();
}

int func_0011B128(Bink *bink)
{
    unsigned char *cursor;
    unsigned int sound_done;
    unsigned int video_done;
    int old_index;
    int id;
    int suspended = 0;

    if (bink == 0 || bink->last_frame == bink->frame)
        return 0;

    if (bink->restart_clock) {
        bink->restart_clock = 0;
        if (bink->sound_enabled) {
            func_0011D4B0(bink, 0);
            func_0011D4B0(bink, 1);
        }
        bink->timeline_start = 0;
        bink->timing_counter = 0;
        bink->timeline_adjustment = 0;
    }

    bink->skipped = 0;
    bink->io.working = 1;
    bink->decode_start_time = func_00126F68();
    old_index = bink->history_index;
    bink->history_index = old_index - 1;
    if (bink->history_index < 0)
        bink->history_index = bink->history_count - 1;
    bink->history_start[bink->history_index] = bink->decode_start_time;
    bink->history_video[bink->history_index] = bink->video_time;
    bink->history_sound[bink->history_index] = bink->sound_time;
    bink->history_copy[bink->history_index] = bink->copy_time;
    bink->history_read[bink->history_index] = bink->io.read_time;
    bink->history_idle[bink->history_index] = bink->io.idle_time;
    bink->history_fill[bink->history_index] = bink->io.fill_time;

    if (bink->first_decode_time == 0) {
        bink->history_start[old_index] = bink->decode_start_time - func_00128670(1000, bink->rate_divisor, bink->rate);
        bink->io.fill_time = 0;
        bink->io.idle_time = 0;
        bink->first_decode_time = bink->decode_start_time;
    } else {
        if (bink->track_count)
            func_00119488(bink);
    }

    bink->time_before_decode = bink->decode_start_time;
    cursor = bink->frame_data;
    if (bink->io.failed)
        bink->read_error = 1;
    if (bink->read_error)
        return 1;

    for (id = 0; id < bink->file_track_count; id++) {
        unsigned int chunk = *(unsigned int *)cursor;
        unsigned char *next;
        int track;

        cursor += 4;
        for (track = 0; track < bink->track_count; track++) {
            if (bink->selected_tracks[track] == id)
                goto found;
        }
        track = -1;
found:
        next = cursor + chunk;
        if (track != -1 && chunk != 0) {
            unsigned int remaining = *(unsigned int *)cursor;
            const unsigned char *input = cursor + 4;

            if (!suspended) {
                suspended = 1;
                func_00122000(D_001B2D30, bink->sound_callback);
            }
            while (remaining) {
                short *samples;
                unsigned int bytes;
                unsigned int room = bink->tracks[track].capacity - bink->tracks[track].buffered;

                func_0012B840(bink->tracks[track].decoder, &samples, &bytes, input, &input);
                if (bytes > remaining)
                    bytes = remaining;
                remaining -= bytes;
                if (bytes > room) {
                    room = bytes - room;
                    bink->tracks[track].read += room;
                    LockedAdd(&bink->tracks[track].buffered, -room);
                    if (bink->tracks[track].read > bink->tracks[track].end)
                        bink->tracks[track].read -= bink->tracks[track].capacity;
                }
                LockedAdd(&bink->tracks[track].buffered, bytes);
                room = bink->tracks[track].end - bink->tracks[track].write;
                if (room < bytes) {
                    if (room) {
                        func_001270B0(bink->tracks[track].write, samples, room);
                        bytes -= room;
                        samples = (short *)((unsigned char *)samples + room);
                    }
                    func_001270B0(bink->tracks[track].start, samples, bytes);
                    bink->tracks[track].write = bink->tracks[track].start + bytes;
                } else {
                    func_001270B0(bink->tracks[track].write, samples, bytes);
                    bink->tracks[track].write += bytes;
                }
            }
        }
        cursor = next;
    }
    if (suspended)
        func_00122010(D_001B2D30, bink->sound_callback);

    sound_done = func_00126F68();
    if (bink->video_enabled && bink->planes) {
        if (!bink->request_skip)
            func_001278F8(bink->mask, 0, bink->mask_bytes);
        if (!bink->preloaded && !bink->io.synchronous) {
            unsigned int wanted = bink->min_io_size < bink->io.capacity ? bink->min_io_size : bink->io.capacity;

            wanted = wanted * 3 / 4;
            if (bink->io.available < wanted) {
                if (func_00121FF8(D_001B2D2C, bink->io_callback)) {
                    bink->io.idle(&bink->io);
                    func_00122010(D_001B2D2C, bink->io_callback);
                } else if (!(bink->open_flags & 0x8000000)) {
                    func_00122030();
                }
            }
        }
        bink->changed_blocks = func_00121A38(bink->planes, bink->mask, bink->mask_pitch, cursor,
                                          bink->frame_offsets[bink->frame - 1] & 1, bink->expand_tables,
                                          bink->open_flags, bink->file_flags);
    }
    if (bink->track_count)
        func_00119488(bink);

    bink->copied_planes = -1;
    bink->elapsed_frames++;
    if (bink->timeline_start == 0) {
        bink->timeline_start = func_00126F68();
        bink->timing_counter = 0;
        bink->timeline_frame = bink->elapsed_frames - 1;
    }
    video_done = func_00126F68();
    bink->decode_end_time = video_done;
    bink->sound_time += sound_done - bink->decode_start_time;
    bink->video_time += video_done - sound_done;
    bink->last_frame = bink->frame;
    bink->decoded_frame = bink->frame;
    bink->io.working = 0;
    return 0;
}
