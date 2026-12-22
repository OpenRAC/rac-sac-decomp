/* func_L01_069ED0 -- 300 bytes. LEVEL1.REL:0x069ED0 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x069EE8 (300 bytes linked)
 *
 * Ported from src/levels/01_pokitaru/LEVEL_01_094EA0.c; the two bodies are
 * identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

extern float ceilf(float x);

void func_L01_069ED0(float f, float *lo, float *hi, float *inv, int *cnt, float *c, float *d, float *h)
{
    float hy;
    float dx;
    float dz;

    hy = f * 0.5f;
    lo[0] = c[0] - h[0] * 0.5f;
    lo[1] = c[1] - hy;
    lo[2] = c[2] - h[1] * 0.5f;
    hi[0] = d[0] + h[0] * 0.5f;
    hi[1] = d[1] + hy;
    hi[2] = d[2] + h[1] * 0.5f;
    inv[0] = 1.0f / h[0];
    inv[1] = 1.0f / h[1];
    dx = hi[0] - lo[0];
    dz = hi[2] - lo[2];
    cnt[0] = (int)ceilf(dx * inv[0]);
    if (cnt[0] <= 0) {
        cnt[0] = 1;
    }
    cnt[1] = (int)ceilf(dz * inv[1]);
    if (cnt[1] <= 0) {
        cnt[1] = 1;
    }
}
