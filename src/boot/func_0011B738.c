/* func_0011B738 -- 704 bytes.
 *
 * Advances a movie to its next frame, back to the first one after the last.
 * When a sound track ran dry since the last call, it stops the sound, fills
 * the read buffer to 29/32 and starts the sound again. It adds the waiting
 * time to the statistics, asks for a clock restart when the first frame comes
 * back after more than 300000 timer units, and sets or reads the compressed
 * data of the next frame.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkNextFrame.c.
 */

/* The I/O record is volatile where a background read shares it: the
 * completion handler runs at interrupt time, writes failed, capacity and
 * available, and reads working.
 */
typedef struct BinkIo BinkIo;

struct BinkIo {
    unsigned char fields00[4];
    int (*read)(BinkIo *, unsigned int frame, unsigned int offset, void *target, unsigned int bytes);
    unsigned char fields08[8];
    int (*idle)(BinkIo *);
    unsigned char fields14[0x18];
    volatile unsigned int working;
    unsigned char fields30[0x18];
    volatile unsigned int capacity;
    volatile unsigned int available;
    unsigned char fields50[0xb4];
};

typedef struct {
    unsigned char fields00[0x48];
    int start_frame;
    unsigned char fields4c[0x10];
    unsigned int restart;
    unsigned char fields60[0x11c];
} BinkSoundTrack;

typedef struct Bink {
    unsigned char fields00[8];
    unsigned int frames;
    unsigned int frame;
    unsigned int decoded_frame;
    unsigned char fields14[0xd0];
    unsigned char *frame_data;
    unsigned char *preloaded;
    const unsigned int *frame_offsets;
    BinkIo io;
    unsigned char io_callback[0x40];
    unsigned char fields234[0x30];
    unsigned int wait_started;
    unsigned int timeline_start;
    unsigned char fields26c[0x30];
    unsigned int total_wait;
    unsigned char fields2a0[0x38];
    unsigned int loop_time;
    unsigned int restart_clock;
    unsigned char fields2e0[8];
    unsigned int track_count;
    unsigned int sound_restarts;
    BinkSoundTrack *tracks;
    unsigned int request_skip;
    unsigned int skipped;
    unsigned char fields2fc[0x2c];
    unsigned int timeline_adjustment;
    unsigned char fields32c[4];
    unsigned int timing_counter;
    unsigned char fields334[0x0c];
    unsigned char sound_callback[0x40];
} Bink;

extern int D_001B2D2C;
extern int D_001B2D30;
extern unsigned int func_00126F68(void);
extern void func_00119488(Bink *);
extern int func_0011D4B0(Bink *, int);
extern void func_00122008(int, void *, int, void *);
extern void func_00122010(int, void *);

static __inline__ unsigned int NextFrame(const Bink *bink)
{
    unsigned int frame = 1;

    if (bink->frame < bink->frames)
        frame = bink->frame + 1;
    return frame;
}

void func_0011B738(Bink *bink)
{
    unsigned int i;
    unsigned int next;
    unsigned int now;
    int restart = 0;

    if (!bink)
        return;

    bink->io.working = 1;
    bink->skipped = 0;
    bink->io.working = 0;
    for (i = 0; i < bink->track_count; i++) {
        if (bink->tracks[i].restart) {
            bink->tracks[i].restart = 0;
            if (bink->frame > 1 && bink->tracks[i].start_frame >= (int)bink->frame)
                restart = 1;
        }
    }
    if (restart) {
        bink->sound_restarts++;
        func_00122008(D_001B2D30, bink->sound_callback, D_001B2D2C, bink->io_callback);
        func_0011D4B0(bink, 0);
        while (bink->io.available < bink->io.capacity * 29 / 32) {
            if (!bink->io.idle(&bink->io))
                break;
        }
        bink->timeline_start = 0;
        bink->timeline_adjustment = 0;
        bink->timing_counter = 0;
        func_0011D4B0(bink, 1);
        func_00122010(D_001B2D30, bink->sound_callback);
        func_00122010(D_001B2D2C, bink->io_callback);
    }

    bink->io.working = 1;
    if (bink->track_count)
        func_00119488(bink);
    now = func_00126F68();
    if (bink->wait_started) {
        bink->total_wait += now - bink->wait_started;
        bink->wait_started = 0;
    }

    next = NextFrame(bink);
    bink->skipped = 0;
    if (next)
        next--;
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
    bink->io.working = 0;
    bink->frame = next + 1;
}
