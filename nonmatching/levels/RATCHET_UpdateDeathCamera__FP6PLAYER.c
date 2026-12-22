/* RATCHET_UpdateDeathCamera__FP6PLAYER -- 440 bytes. LEVEL3.REL:0x1172B8 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * The body carries one more local data reference than the donor's
 * source can name: the symbol D_L03_003DC818 is a module-local
 * address of LEVEL3.REL, and this body lives in five modules whose
 * local data sits at five different addresses.
 *
 * Ported from src/levels/shared/ArenaTeleportTrap_UpdateDeathCamera__FP6PLAYER.c of this repository; the two bodies
 * are identical byte for byte.
 *
 * Reopen by naming the fifth global with its retail symbol in every
 * module, or by resolving the local data base the way the gadget
 * bodies do, and prove the source again at the five placements.
 */

extern float D_L03_003DC858;
extern float D_L03_003DC808[3];
extern float D_L03_003DC838[3];
extern char D_L03_003DC7F8[];
extern char D_L03_003DC818[];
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

    a = D_L03_003DC858 + 0.06666667f;
    b = 1.0f;
    t = *Min(&a, &b);
    D_L03_003DC858 = t;
    Sub3(d, (float *)(self + 0x30), D_L03_003DC808);
    NormOr(dir, d, D_L03_003DC838);
    SlerpVec3__FP4VEC3PC4VEC3T1f(out, D_L03_003DC7F8, dir, t);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(D_L03_003DC818, D_L03_003DC818 + 0x10, out, D_L03_003DC7F8 - 0x10, D_L03_003DC7F8 - 0x20);
    dst = (float *)(D_L03_003DC818 + 0x20);
    dst[0] = out[0];
    dst[1] = out[1];
    dst[2] = out[2];
}
