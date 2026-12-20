/* Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints -- 964 bytes. LEVEL1.REL 0x0392B0 (30 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x2AC; 2 of 241 words differ.
 * Almost everything matches. In the first damped filter the compiler puts
 * the multiplication result in a different floating-point register than
 * retail, and the following add reads that register. This is purely a
 * floating-point register allocation mismatch.
 *
 * Advances a planar target follower: measures the distance and heading from
 * the stored position to a new position, clamps the distance, heading and
 * their rates against per-quantity limits, then updates four damped
 * smoothing filters and stores the new position and heading.
 *
 * Reopen with a form where the small-distance threshold or another early
 * constant stays live past the first filter (for example by reusing it in a
 * later comparison or an inlined helper), since retail seems to keep that
 * constant's register occupied while the compiler frees it.
 */
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float fabsf(float x);

static __inline__ float Clamp(float v, float *r)
{
    float *res;
    float *hi;

    res = &v;
    hi = r + 1;
    if (v < r[0])
        res = r;
    else if (*hi < v)
        res = hi;
    return *res;
}

static __inline__ int IsSmall(float v)
{
    int r = 1;

    if (!(fabsf(v) <= 9.999999747378752e-06f))
        r = 0;
    return r;
}

static __inline__ float Norm2(float *v)
{
    float d2;
    float one = 1.0f;
    float len;
    float r;
    float x;
    float z;

    d2 = v[0] * v[0] + v[1] * v[1];
    if (d2 < 9.5367431640625e-07f)
        return 0.0f;
    len = sqrtf(d2);
    d2 = one / len;
    v[0] = d2 * v[0];
    v[1] = d2 * v[1];
    return len;
}

void Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints(float *p, const float *q, float *t)
{
    float dir[2];
    float dist;
    float ang;
    float dd;
    float da;
    float db;
    float a;
    float a1;
    float a2;
    float a3;
    float a4;
    float b1;
    float b2;
    float b3;
    float b4;
    unsigned char small;
    float *c1;
    float *c2;
    float *c3;

    dir[0] = q[0] - p[0];
    dir[1] = q[2] - p[1];
    dist = Norm2(dir);
    ang = p[2];
    dd = dist - p[3];
    small = IsSmall(dist);
    if (!small)
        ang = atan2f(dir[1], dir[0]);
    da = ang - p[2];
    if (da > 3.1415927410125732f)
        da -= 6.2831854820251465f;
    else if (da < -3.1415927410125732f)
        da += 6.2831854820251465f;
    db = da - p[5];
    p[3] = Clamp(dist, t);
    p[4] = Clamp(dd, t + 4);
    p[5] = Clamp(da, t + 8);
    p[6] = Clamp(db, t + 12);
    c1 = t + 4;
    c2 = t + 8;
    c3 = t + 12;
    a1 = (p[11] + (p[7] - p[3]) * t[2]) * t[3];
    b1 = a1 + (p[7] - p[3]) * t[3];
    p[11] = a1 - b1 * t[2];
    p[7] = b1 + p[3];
    a2 = (p[12] + (p[8] - p[4]) * c1[2]) * c1[3];
    b2 = a2 + (p[8] - p[4]) * c1[3];
    p[12] = a2 - b2 * c1[2];
    p[8] = b2 + p[4];
    a3 = (p[13] + (p[9] - p[5]) * c2[2]) * c2[3];
    b3 = a3 + (p[9] - p[5]) * c2[3];
    p[13] = a3 - b3 * c2[2];
    p[9] = b3 + p[5];
    a4 = (p[14] + (p[10] - p[6]) * c3[2]) * c3[3];
    b4 = a4 + (p[10] - p[6]) * c3[3];
    p[14] = a4 - b4 * c3[2];
    p[10] = b4 + p[6];
    p[0] = q[0];
    p[1] = q[2];
    p[2] = ang;
}
