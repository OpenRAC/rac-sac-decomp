/* func_0015A0F0 -- 356 bytes.
 *
 * A function of the boot executable at 0x0015A0F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Places one of the eight speakers at x and z (y is 0), stores whether it is
 * active and works out its angle in degrees, from 0 to 359, with an integer
 * approximation of the arc tangent in units of 1/1024 (half a turn is 3216).
 * Returns 37 for an index above 7, otherwise the result of func_001579C0.
 */

typedef struct Speaker {
    int index;                      /* 0x00 */
    float x;                        /* 0x04 */
    float y;                        /* 0x08 */
    float z;                        /* 0x0C */
    int angle;                      /* 0x10 */
    int unk_14;                     /* 0x14 */
    int active;                     /* 0x18 */
} Speaker;
typedef struct System {
    char pad_000[0x988];
    Speaker speakers[8];            /* 0x988 */
} System;

extern int func_001579C0(System *self);

static __inline__ int Degrees(int y, int x)
{
    int size;
    int quarter;
    int threeQuarters;
    int ratio;
    int angle;
    int result;

    if (!x && !y) return 0;
    y <<= 10;
    x <<= 10;
    size = (y < 0 ? -y : y) + 1;
    quarter = 804;
    threeQuarters = 2412;
    if (x >= 0) {
        ratio = (x - size) / ((x + size) >> 10);
        angle = quarter - (ratio * quarter >> 10);
    } else {
        ratio = (x + size) / ((size - x) >> 10);
        angle = threeQuarters - (ratio * quarter >> 10);
    }
    if (y < 0) angle = -angle;
    angle *= 180;
    angle /= 3216;
    result = angle + 360;
    if (angle >= 0) {
        if (angle >= 360) angle -= 360;
        result = angle;
    }
    return result;
}

int func_0015A0F0(System *self, unsigned int index, float x, float z, int active)
{
    if (index >= 8) return 37;
    self->speakers[index].index = index;
    self->speakers[index].x = x;
    self->speakers[index].y = 0.0f;
    self->speakers[index].z = z;
    self->speakers[index].active = active;
    self->speakers[index].angle = Degrees((int)(x * 256.0f), (int)(z * 256.0f));
    return func_001579C0(self);
}
