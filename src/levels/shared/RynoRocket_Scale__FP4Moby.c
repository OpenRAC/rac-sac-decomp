/* RynoRocket_Scale__FP4Moby -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rescales the three direction vectors of the object's basis to a length of 2.
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_04_1C7E88.c.
 */
extern float sqrtf(float x);

typedef struct Moby {
    float a[4]; /* 0x00 */
    float b[4]; /* 0x10 */
    float c[4]; /* 0x20 */
} Moby;

static inline void set_len(float *v, float len)
{
    float len2;
    float k;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (!(len2 < 9.536743e-07f)) {
        k = len / sqrtf(len2);
        v[0] *= k;
        v[1] *= k;
        v[2] *= k;
    }
}

void RynoRocket_Scale__FP4Moby(Moby *self)
{
    set_len(self->c, 2.0f);
    set_len(self->a, 2.0f);
    set_len(self->b, 2.0f);
}
