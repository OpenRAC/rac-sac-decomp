/* NearestPointOnLineAndTriangleLocal__FPfT0PC4VEC3N22 -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Treats the origin as the query point against a triangle in the xy plane.
 * When the three signed areas agree and their sum is not near zero, it writes
 * the interpolated z and the three barycentric weights and returns 0.
 * Otherwise it takes the closest of the three edges, writes that edge's
 * height and its two weights, and returns the squared distance.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_11E790.c.
 */

extern float fabsf(float x);
extern float NearestPointOnLineAndSegmentLocal__FPfT0PC4VEC3T2(float *outZ, float *outT, float *p, float *q);

float NearestPointOnLineAndTriangleLocal__FPfT0PC4VEC3N22(float *outZ, float *w, float *p0, float *p1, float *p2)
{
    float a;
    float b;
    float c;
    float s;
    float inv;
    float wa;
    float wb;
    float u;
    float v;
    float t;
    float best;
    float d;
    float z0;
    float t0;
    float z1;
    float t1;
    float z2;
    float t2;

    a = p0[0] * p1[1] - p1[0] * p0[1];
    b = p1[0] * p2[1] - p2[0] * p1[1];
    c = p2[0] * p0[1] - p0[0] * p2[1];
    if (a * b >= 0.0f && b * c >= 0.0f) {
        s = a + c + b;
        if (9.5367431640625e-07f < fabsf(s)) {
            inv = 1.0f / s;
            wa = b * inv;
            wb = c * inv;
            t = 1.0f - wa - wb;
            *outZ = wa * p0[2] + wb * p1[2] + t * p2[2];
            w[0] = wa;
            w[1] = wb;
            w[2] = t;
            return 0.0f;
        }
    }
    best = NearestPointOnLineAndSegmentLocal__FPfT0PC4VEC3T2(&z0, &t0, p2, p0);
    v = 0.0f;
    u = t0;
    d = NearestPointOnLineAndSegmentLocal__FPfT0PC4VEC3T2(&z1, &t1, p0, p1);
    if (d < best) {
        best = d;
        u = 1.0f - t1;
        v = t1;
        z0 = z1;
    }
    d = NearestPointOnLineAndSegmentLocal__FPfT0PC4VEC3T2(&z2, &t2, p1, p2);
    if (d < best) {
        best = d;
        v = 1.0f - t2;
        z0 = z2;
        u = 0.0f;
    }
    *outZ = z0;
    w[0] = u;
    w[1] = v;
    w[2] = 1.0f - u - v;
    return best;
}
