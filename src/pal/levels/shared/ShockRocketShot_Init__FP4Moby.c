/* ShockRocketShot_Init__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Initialises a shock rocket shot: links its content record to the
 * content vtable when the record exists, sets the timer to 50.0, clears
 * the mode byte and the record counters, and sets the 0.96 factor.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1ABD18.c.
 */

extern char _vt$22ShockRocketShotContent[];

typedef struct ShockRocketShotState {
    char pad00[0x04];
    void *vt;                   /* 0x04 */
    int w08;                    /* 0x08 */
    int arr[3];                 /* 0x0C..0x14 */
    char pad18[0x28 - 0x18];
    float f28;                  /* 0x28 */
    char pad2C[0x38 - 0x2C];
    int w38;                    /* 0x38 */
} ShockRocketShotState;

typedef struct ShockRocketShotMoby {
    char pad00[0x45];
    unsigned char b45;          /* 0x45 */
    char pad46[0x58 - 0x46];
    ShockRocketShotState *state; /* 0x58 */
    char pad5C[0x70 - 0x5C];
    float f70;                  /* 0x70 */
} ShockRocketShotMoby;

int ShockRocketShot_Init__FP4Moby(ShockRocketShotMoby *self)
{
    ShockRocketShotState *s = self->state;
    unsigned int i;

    if (s != 0) {
        s->vt = _vt$22ShockRocketShotContent;
    }
    self->f70 = 50.0f;
    self->b45 = 0;
    i = 0;
    do {
        s->arr[i] = 0;
        i++;
    } while (i < 3);
    s->w08 = 0;
    s->f28 = 24.0f * (1.0f / 25.0f);
    s->w38 = 0;
    return 1;
}
