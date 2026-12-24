/* func_0011C150 -- 584 bytes.
 *
 * A function of the boot executable at 0x0011C150; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tells whether it is too early to show the next frame of a movie: returns 1
 * while the program should wait and 0 when the frame is due, when the movie is
 * paused or when the handle is null. Moves the queued sound on, keeps the time
 * statistics, and shifts the time line when the player is late. While it waits
 * it gives the file reader time to read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkWait.c.
 */

typedef struct {
    unsigned char reserved00[0x6c];
    unsigned int timing_scale;
} BinkTimingTrack;

typedef struct BinkIoState BinkIoState;

struct BinkIoState {
    unsigned char reserved00[0x10];
    int (*idle)(BinkIoState *);
    unsigned char reserved14[0xf0];
    unsigned char callback_state[0x40];
};

typedef struct BinkWaitState {
    unsigned char reserved00[0x0c];
    unsigned int frame;
    unsigned char reserved10[4];
    unsigned int rate;
    unsigned int rate_divisor;
    int paused;
    unsigned char reserved20[0xbc];
    int io_status;
    unsigned char reservede0[8];
    int io_waiting;
    unsigned char reservedec[4];
    BinkIoState io;
    unsigned char reserved234[0x24];
    unsigned int timing_frame;
    unsigned char reserved25c[8];
    unsigned int wait_started;
    unsigned int timeline_start;
    unsigned int timeline_frame;
    int late_threshold;
    unsigned int decode_started;
    unsigned int longest_decode;
    unsigned int longest_decode_frame;
    unsigned int second_longest_decode;
    unsigned int second_longest_decode_frame;
    int timing_ready;
    unsigned char reserved28c[0x10];
    unsigned int total_wait;
    unsigned char reserved2a0[0x48];
    unsigned int track_count;
    unsigned char reserved2ec[4];
    BinkTimingTrack *track;
    unsigned char reserved2f4[0x34];
    unsigned int timeline_adjustment;
    unsigned int adjustment_step;
    unsigned int timing_counter;
} BinkWaitState;

extern int D_001B2D2C;
extern unsigned int func_00126F68(void);
extern void func_00119488(BinkWaitState *);
extern int func_00128670(unsigned int, unsigned int, unsigned int);
extern int func_001287A0(unsigned int, unsigned int, int);
extern int func_00121FF8(int handler, void *state);
extern void func_00122010(int handler, void *state);

int func_0011C150(BinkWaitState *bink)
{
    unsigned int start, now, duration, adjustment;
    int target, elapsed;

    if (!bink)
        return 0;
    if ((!bink->timing_frame && !bink->io_status) || bink->paused)
        return 0;

    start = bink->timeline_start;
    if (!start) {
        start = bink->timeline_start = func_00126F68();
        bink->timing_counter = 0;
        bink->timeline_frame = bink->timing_frame - 1;
    }
    if (bink->track_count)
        func_00119488(bink);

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

    if (!bink->io_status && (!bink->track_count || bink->timing_ready)) {
        if (!bink->rate)
            return 0;
        target = func_00128670((bink->timing_frame - bink->timeline_frame) * 1000,
                             bink->rate_divisor, bink->rate);
        target = func_001287A0(target, bink->track->timing_scale, 16);
        elapsed = (int)(now - (start + bink->timeline_adjustment));
        if (elapsed >= target) {
            elapsed -= target;
            if (elapsed > bink->late_threshold) {
                if (!bink->track_count) {
                    bink->timeline_start = now;
                    bink->timing_counter = 0;
                    bink->timeline_frame = bink->timing_frame - 1;
                } else {
                    bink->timeline_adjustment = elapsed;
                    bink->adjustment_step = func_00128670(elapsed,
                                                   bink->rate_divisor, bink->rate);
                }
            }
            adjustment = bink->timeline_adjustment;
            if (adjustment < bink->adjustment_step)
                bink->timeline_adjustment = 0;
            else
                bink->timeline_adjustment = adjustment - bink->adjustment_step;
            return 0;
        }
    }

    if (!bink->io_waiting &&
        func_00121FF8(D_001B2D2C, bink->io.callback_state)) {
        bink->io.idle(&bink->io);
        func_00122010(D_001B2D2C, bink->io.callback_state);
    }
    return 1;
}
