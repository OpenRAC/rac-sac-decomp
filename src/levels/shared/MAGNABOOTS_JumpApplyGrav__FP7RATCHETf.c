/* MAGNABOOTS_JumpApplyGrav__FP7RATCHETf -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales a gravity-style vector by the given factor and adds it to the
 * ratchet's velocity vector.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_055C38.c.
 */

struct RATCHET;

static __inline__ void Scale3(float *d, float *s, float k)
{
    d[0] = k * s[0];
    d[1] = k * s[1];
    d[2] = k * s[2];
}

static __inline__ void Add3(float *t, float *v)
{
    t[0] = t[0] + v[0];
    t[1] = t[1] + v[1];
    t[2] = t[2] + v[2];
}

void MAGNABOOTS_JumpApplyGrav__FP7RATCHETf(struct RATCHET *self, float scale)
{
    float value[3];

    Scale3(value, (float *)((char *)self + 0x1EC), scale);
    Add3((float *)((char *)self + 0xCD0), value);
}
