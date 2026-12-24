/* func_0015D220 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015D220; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the usage at 0x24 through the pointer. Returns 0, or 37 when the pointer
 * is null.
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

int func_0015D220(TimeUnit *self, float *usage)
{
    if (!usage) return 37;
    *usage = self->usage;
    return 0;
}
