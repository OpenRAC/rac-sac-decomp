/* KillEffect__14QwarkLaserEyesP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the three beams of the laser eyes, then the callback of the moby.
 */

typedef struct Moby Moby;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Line_Group {
    char unk_00[0x60];
} Line_Group;

typedef struct QwarkLaserEyes {
    int unk_00[2];                          /* 0x00 */
    const VMethod *vtbl;                    /* 0x08 */
    Moby *moby;                             /* 0x0C */
    Line_Group lines[3];                    /* 0x10 */
    float length;                           /* 0x130 */
} QwarkLaserEyes;

extern void Line_Stop__FP10Line_Group(Line_Group *lines);

void KillEffect__14QwarkLaserEyesP4Moby(QwarkLaserEyes *self, Moby *moby)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        Line_Stop__FP10Line_Group(&self->lines[i]);
    }
    self->vtbl[4].func((char *)self + self->vtbl[4].delta, moby);
}
