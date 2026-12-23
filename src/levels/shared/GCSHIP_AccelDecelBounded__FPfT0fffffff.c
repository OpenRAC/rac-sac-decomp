/* GCSHIP_AccelDecelBounded__FPfT0fffffff -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a position by one step from a velocity, an acceleration, a
 * deceleration, a speed limit and a range. Above the limit it brakes toward
 * the limit; otherwise it accelerates toward it, but brakes when the stopping
 * point would leave the range. It clamps the new position to the range and
 * writes the position and the new velocity.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_1366D8.c.
 */

extern float fabsf(float x);

static __inline__ float Sign(float x)
{
    return x < 0.0f ? -1.0f : 1.0f;
}

static __inline__ float Clamp(float x, float lo, float hi)
{
    float a = x + lo + fabsf(lo - x);
    float b = hi + hi;

    return (a + b - fabsf(b - a)) * 0.25f;
}

void GCSHIP_AccelDecelBounded__FPfT0fffffff(float *outP, float *outW, float p, float v, float w, float k, float lim, float lo, float hi)
{
    float s;
    float av;
    float x;

    s = Sign(v);
    av = v * s;
    if (lim < av) {
        float ex = av - lim;
        float d = -k * s;
        float lv = lim * s;

        if (ex < k) {
            float t = ex / k;

            x = p + v * t + d * 0.5f * t * t + lv - lv * t;
            w = lv;
        } else {
            x = p + v + d * 0.5f;
            w = v + d;
        }
    } else {
        float t = av / k;
        float m = (lo + hi) * 0.5f;
        float half = m - lo;
        float stop = p + v * t + w * 0.5f - s * 0.5f * k * t * t;
        float off = stop - m;
        float s2 = Sign(off);

        off = off * s2;
        if (half < off) {
            if (t < 1.0f) {
                x = stop;
                w = 0.0f;
            } else {
                float d = -k * s2;

                x = p + v + d * 0.5f;
                w = v + d;
            }
        } else {
            float s3 = Sign(w);
            float lv = lim * s3;
            float dv = lv - v;

            if (dv * s3 < s3 * w) {
                float t2 = dv / w;

                x = p + v * t2 + w * 0.5f * t2 * t2 + lv - lv * t2;
                w = lv;
            } else {
                float next = v + w;

                x = p + v + w * 0.5f;
                w = next;
            }
        }
    }
    *outP = Clamp(x, lo, hi);
    *outW = w;
}
