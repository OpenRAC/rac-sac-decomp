/* RATCHET_UpdateDeathCamera__FP6PLAYER -- 440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the death camera blend phase, builds the unit direction from the
 * player position to a stored point and updates the stored camera direction.
 */

extern float D_L03_003DD888;
extern float D_L03_003DD838[3];
extern float D_L03_003DD868[3];
extern char D_L03_003DD828[];
extern char D_L03_003DD848[];
extern float sqrtf(float value);
extern void SlerpVec3__FP4VEC3PC4VEC3T1f(float *out, char *a, float *dir, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(char *a, char *b, float *c, char *d, char *e);

static __inline__ float *Min(float *a, float *b)
{
    if (*a < *b) {
        return a;
    }
    return b;
}

static __inline__ void Sub3(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ void NormOr(float *out, float *v, float *fallback)
{
    float len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.536743e-7f) {
        out[0] = fallback[0];
        out[1] = fallback[1];
        out[2] = fallback[2];
    } else {
        float k = 1.0f / sqrtf(len2);
        out[0] = k * v[0];
        out[1] = k * v[1];
        out[2] = k * v[2];
    }
}

void RATCHET_UpdateDeathCamera__FP6PLAYER(char *self)
{
    float d[3];
    float dir[3];
    float out[3];
    float a;
    float b;
    float t;
    float *dst;

    a = D_L03_003DD888 + 1.0f / (0.5f * 25.0f);
    b = 1.0f;
    t = *Min(&a, &b);
    D_L03_003DD888 = t;
    Sub3(d, (float *)(self + 0x30), D_L03_003DD838);
    NormOr(dir, d, D_L03_003DD868);
    SlerpVec3__FP4VEC3PC4VEC3T1f(out, D_L03_003DD828, dir, t);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(D_L03_003DD848, D_L03_003DD848 + 0x10, out, D_L03_003DD828 - 0x10, D_L03_003DD828 - 0x20);
    dst = (float *)(D_L03_003DD848 + 0x20);
    dst[0] = out[0];
    dst[1] = out[1];
    dst[2] = out[2];
}
