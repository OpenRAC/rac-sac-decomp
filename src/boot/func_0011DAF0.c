/* func_0011DAF0 -- 152 bytes.
 *
 * A function of the boot executable at 0x0011DAF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tells whether a movie is so late that the next frame should be skipped.
 * Computes the due time of the frame from the frame rate and the speed of the
 * first sound track and compares it with the time that has passed. Returns 1
 * when the delay is greater than the allowed one and 0 otherwise.
 */

typedef struct {
    unsigned char fields00[0x6c];
    unsigned int timing_scale;
} BinkSound;

typedef struct {
    unsigned char fields000[0x14];
    unsigned int rate;                  /* 0x014 */
    unsigned int rate_divisor;          /* 0x018 */
    unsigned char fields01c[0x23c];
    unsigned int timing_frame;          /* 0x258 */
    unsigned char fields25c[0x0c];
    unsigned int timeline_start;        /* 0x268 */
    unsigned int timeline_frame;        /* 0x26c */
    unsigned int late_threshold;        /* 0x270 */
    unsigned char fields274[0x7c];
    BinkSound *tracks;                  /* 0x2f0 */
    unsigned char fields2f4[0x34];
    unsigned int timeline_adjustment;   /* 0x328 */
} Bink;

extern unsigned int func_00126F68(void);
extern unsigned int func_00128670(unsigned int, unsigned int, unsigned int);
extern int func_001287A0(unsigned int, unsigned int, int);

int func_0011DAF0(Bink *bink)
{
    unsigned int target;
    unsigned int elapsed;

    target = func_00128670((bink->timing_frame - bink->timeline_frame) * 1000, bink->rate_divisor, bink->rate);
    target = func_001287A0(target, bink->tracks->timing_scale, 16);
    elapsed = func_00126F68() - (bink->timeline_start + bink->timeline_adjustment);
    if (elapsed >= target) {
        if (elapsed - target > bink->late_threshold)
            return 1;
    }
    return 0;
}
