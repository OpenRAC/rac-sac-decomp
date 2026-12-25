/* func_0011BB88 -- 1032 bytes.
 *
 * A function of the boot executable at 0x0011BB88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a movie to a frame. The frame is limited to the range of the movie. With
 * flag 1 the picture goes straight to the frame, otherwise decoding starts at the
 * key frame before it. For a movie with sound, unless flag 2 is set, it starts at
 * least one second before the frame, or at the first frame; the picture is turned
 * off until the key frame, or with flag 1 the frame itself, is reached. A movie
 * that already stands between the start and the frame decodes on from its place.
 * With both flags only the data of the frame is read. Sound is turned off and its
 * callback suspended while frames are skipped.
 *
 * The working field is shared with the completion handler of the background reads,
 * which runs at interrupt time.
 */

typedef struct BinkIo BinkIo;

struct BinkIo {
    unsigned char fields00[4];
    int (*read)(BinkIo *, unsigned int frame, unsigned int offset, void *target, unsigned int bytes);
    unsigned char fields08[0x24];
    volatile unsigned int working;              /* 0x2c */
    unsigned char fields30[0xd4];
};

typedef struct Bink {
    unsigned char fields000[8];
    unsigned int frames;                        /* 0x008 */
    unsigned int frame;                         /* 0x00c */
    unsigned int decoded_frame;                 /* 0x010 */
    unsigned int rate;                          /* 0x014 */
    unsigned int rate_divisor;                  /* 0x018 */
    unsigned char fields01c[0xc8];
    unsigned char *frame_data;                  /* 0x0e4 */
    unsigned char *preloaded;                   /* 0x0e8 */
    const unsigned int *frame_offsets;          /* 0x0ec */
    BinkIo io;                                  /* 0x0f0 */
    unsigned char fields1f4[0x74];
    unsigned int timeline_start;                /* 0x268 */
    unsigned char fields26c[0x1c];
    unsigned int sound_enabled;                 /* 0x288 */
    unsigned int video_enabled;                 /* 0x28c */
    unsigned char fields290[0x44];
    unsigned int last_frame;                    /* 0x2d4 */
    unsigned int loop_time;                     /* 0x2d8 */
    unsigned int restart_clock;                 /* 0x2dc */
    unsigned char fields2e0[8];
    unsigned int track_count;                   /* 0x2e8 */
    unsigned char fields2ec[8];
    unsigned int request_skip;                  /* 0x2f4 */
    unsigned int skipped;                       /* 0x2f8 */
    unsigned char fields2fc[0x34];
    unsigned int timing_counter;                /* 0x330 */
    unsigned char fields334[0x0c];
    unsigned char sound_callback[0x40];         /* 0x340 */
} Bink;

extern int D_001B2D30;
extern unsigned int func_00126F68(void);
extern void func_00119488(Bink *bink);
extern int func_0011B128(Bink *bink);
extern void func_0011B738(Bink *bink);
extern unsigned int func_0011B9F8(Bink *bink, unsigned int frame, int flags);
extern int func_0011D4B0(Bink *bink, int on);
extern int func_0011D850(Bink *bink, int value);
extern void func_00122000(int handler, void *state);
extern void func_00122010(int handler, void *state);

/* Sets or reads the compressed data of a frame and makes it the current one. */
static __inline__ void LoadFrame(Bink *bink, unsigned int next)
{
    if (next)
        next--;
    bink->skipped = 0;
    if (bink->track_count)
        func_00119488(bink);
    bink->decoded_frame = bink->frame;
    if (next == 0) {
        unsigned int time = func_00126F68();

        if (!bink->loop_time)
            bink->loop_time = time;
        if (time - bink->loop_time > 300000) {
            bink->loop_time = time;
            bink->restart_clock = 1;
        }
    }
    if (bink->preloaded) {
        bink->frame_data = bink->preloaded + ((bink->frame_offsets[next] & ~1) - (bink->frame_offsets[0] & ~1));
    } else {
        bink->io.read(&bink->io, next, bink->frame_offsets[next] & ~1, bink->frame_data,
                      (bink->frame_offsets[next + 1] & ~1) - (bink->frame_offsets[next] & ~1));
    }
    if (bink->track_count)
        func_00119488(bink);
    bink->frame = next + 1;
}

void func_0011BB88(Bink *bink, unsigned int frame, int flags)
{
    unsigned int start, first, key, second;
    unsigned int video, sound;

    if (!bink)
        return;

    bink->io.working = 1;
    if (frame == 0)
        frame = 1;
    if (frame > bink->frames)
        frame = bink->frames;

    if ((flags & 2) || !bink->track_count) {
        start = frame;
    } else {
        second = bink->rate - 1;
        second = (second + bink->rate_divisor) / bink->rate_divisor;
        start = frame - second;
        if (second >= frame)
            start = 1;
    }

    if (bink->frame != frame) {
        if ((flags & 3) != 3) {
            key = (flags & 1) ? frame : func_0011B9F8(bink, frame, 0);
            if (start < key) {
                first = start;
                video = bink->video_enabled;
                func_0011D850(bink, 0);
            } else {
                first = key;
                video = 0;
            }
            if (frame < bink->frame || first > bink->frame) {
                LoadFrame(bink, first);
                if (first == frame)
                    goto done;
            }

            func_00122000(D_001B2D30, bink->sound_callback);
            sound = bink->sound_enabled;
            if (sound)
                func_0011D4B0(bink, 0);
            if (bink->frame != bink->last_frame) {
                func_0011B128(bink);
                bink->request_skip = 1;
            }
            func_0011B738(bink);
            while (bink->frame != frame) {
                if (video && bink->frame == key) {
                    func_0011D850(bink, 1);
                    video = 0;
                }
                func_0011B128(bink);
                bink->request_skip = 1;
                func_0011B738(bink);
            }
            bink->timeline_start = 0;
            bink->timing_counter = 0;
            if (video)
                func_0011D850(bink, 1);
            func_00122010(D_001B2D30, bink->sound_callback);
            if (sound)
                func_0011D4B0(bink, 1);
        } else {
            LoadFrame(bink, frame);
        }
    }
done:
    bink->io.working = 0;
}
