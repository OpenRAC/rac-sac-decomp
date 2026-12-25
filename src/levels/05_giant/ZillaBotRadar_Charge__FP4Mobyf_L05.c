/* ZillaBotRadar_Charge__FP4Mobyf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Colours the radar and the tie it hangs on by the charge: white when full, else a
 * blend from white towards red.
 */

typedef struct Tie {
    char pad_00[0x5C];
    unsigned int color;             /* 0x5C */
} Tie;

typedef struct RadarParams {
    Tie *tie;                       /* 0x00 */
} RadarParams;

typedef struct Moby {
    char pad_00[0x54];
    RadarParams *params;            /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
    unsigned int color;             /* 0x68 */
} Moby;

extern float fabsf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ int IsNear(float a, float b, float tolerance)
{
    int near = 1;

    if (!(fabsf(a - b) <= tolerance)) {
        near = 0;
    }
    return near;
}

void ZillaBotRadar_Charge__FP4Mobyf(Moby *self, float charge)
{
    Tie *tie = self->params->tie;
    unsigned char full = IsNear(charge, 1.0f, 0.00001f);

    if (full) {
        self->flags &= ~0x80;
        self->color = 0xFFFFFFFF;
        tie->color = 0xFFFFFFFF;
    } else {
        unsigned int color = MU_LerpColor__FUiUif(0xFFFFFFFF, 0xFF5555FF, charge);

        self->flags |= 0x40;
        self->color = color;
        tie->color = color;
    }
}
