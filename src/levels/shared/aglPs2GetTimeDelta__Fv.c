/* aglPs2GetTimeDelta__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures the frame-to-frame time step from the platform tick counter and
 * stores the reciprocal of the frame rate scale for the time delta. The first
 * call only seeds the counter.
 */

struct PlatformGlobals {
    unsigned char pad_000[0x42C];
    unsigned int tickCur;           /* 0x42C */
    unsigned int tickPrev;          /* 0x430 */
};

struct AglGlobals {
    unsigned char pad_00[0x14];
    float rate;                     /* 0x14 */
    unsigned char pad_18[0x1C];
    float timeDelta;                /* 0x34 */
};

extern struct PlatformGlobals gplatformGlobals;
extern struct AglGlobals gaglGlobals;

void aglPs2GetTimeDelta__Fv(void)
{
    unsigned int cur;
    unsigned int prev;

    prev = gplatformGlobals.tickPrev;
    cur = gplatformGlobals.tickCur;
    if (prev != 0) {
        unsigned int delta = cur - prev;

        gaglGlobals.timeDelta = (float)delta / gaglGlobals.rate;
    } else {
        gaglGlobals.timeDelta = 1.0f / gaglGlobals.rate;
    }
    gplatformGlobals.tickPrev = cur;
}
