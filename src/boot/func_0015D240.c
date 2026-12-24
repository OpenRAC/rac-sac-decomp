/* func_0015D240 -- 152 bytes.
 *
 * A function of the boot executable at 0x0015D240; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Pauses or resumes a running measurement. Pauses nest: the outermost pair takes
 * the two times and adds their difference to the pause time.
 */

typedef struct TimeUnit {
    unsigned int start;      /* 0x00 */
    unsigned int end;        /* 0x04 */
    unsigned int pauseStart; /* 0x08 */
    unsigned int pauseEnd;   /* 0x0C */
    unsigned int last;       /* 0x10 */
    unsigned int current;    /* 0x14 */
    float busy;              /* 0x18 */
    float total;             /* 0x1C */
    char pad_20[4];
    float usage;             /* 0x24 */
    int paused;              /* 0x28 */
    unsigned int pauseTime;  /* 0x2C */
    int pauseDepth;          /* 0x30 */
    int running;             /* 0x34 */
} TimeUnit;

extern int func_00149DE0(unsigned int *time);

int func_0015D240(TimeUnit *self, int paused)
{
    if (!self->running) return 0;
    if (paused) {
        if (self->pauseDepth == 0) func_00149DE0(&self->pauseStart);
        self->pauseDepth++;
    } else {
        self->pauseDepth--;
        if (self->pauseDepth == 0) {
            func_00149DE0(&self->pauseEnd);
            if (self->pauseEnd > self->pauseStart) {
                self->pauseTime += self->pauseEnd - self->pauseStart;
            }
        }
    }
    self->paused = paused;
    return 0;
}
