/* NearestPointOnTriangle__FPfPC4VEC3N31 -- 1168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the squared distance between a point and a triangle given by three
 * corners. Solves the closest point in the plane of the triangle and clamps
 * it to the right edge or corner, writes the three barycentric weights of
 * that point to the output array, and returns the squared distance, never
 * below zero.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_11E140.c.
 */

extern float fabsf(float);

float NearestPointOnTriangle__FPfPC4VEC3N31(float *out, float *p, float *v0, float *v1, float *v2)
{
    float e2x, e2y, e2z, e1x, e1y, e1z, dx, dy, dz;
    float a, ab, bb, d, e, det, s, t, sqr, numer, denom, low, high;

    dx = v0[0] - p[0];
    dy = v0[1] - p[1];
    dz = v0[2] - p[2];
    e1x = v1[0] - v0[0];
    e1y = v1[1] - v0[1];
    e1z = v1[2] - v0[2];
    e2x = v2[0] - v0[0];
    e2y = v2[1] - v0[1];
    e2z = v2[2] - v0[2];
    a = e1x * e1x + e1y * e1y + e1z * e1z;
    ab = e1x * e2x + e1y * e2y + e1z * e2z;
    bb = e2x * e2x + e2y * e2y + e2z * e2z;
    d = dx * e1x + dy * e1y + dz * e1z;
    e = dx * e2x + dy * e2y + dz * e2z;
    det = fabsf(a * bb - ab * ab);
    s = ab * e - bb * d;
    t = ab * d - a * e;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (d < 0.0f) {
                    t = 0.0f;
                    if (-d >= a) {
                        s = 1.0f;
                        sqr = a + 2.0f * d;
                    } else {
                        s = -d / a;
                        sqr = d * s;
                    }
                } else {
                    s = 0.0f;
                    if (e >= 0.0f) {
                        t = 0.0f;
                        sqr = 0.0f;
                    } else if (-e >= bb) {
                        t = 1.0f;
                        sqr = bb + 2.0f * e;
                    } else {
                        t = -e / bb;
                        sqr = e * t;
                    }
                }
            } else {
                s = 0.0f;
                if (e >= 0.0f) {
                    t = 0.0f;
                    sqr = 0.0f;
                } else if (-e >= bb) {
                    t = 1.0f;
                    sqr = bb + 2.0f * e;
                } else {
                    t = -e / bb;
                    sqr = e * t;
                }
            }
        } else if (t < 0.0f) {
            t = 0.0f;
            if (d >= 0.0f) {
                s = 0.0f;
                sqr = 0.0f;
            } else if (-d >= a) {
                s = 1.0f;
                sqr = a + 2.0f * d;
            } else {
                s = -d / a;
                sqr = d * s;
            }
        } else {
            float inv = 1.0f / det;
            s *= inv;
            t *= inv;
            sqr = s * (a * s + ab * t + 2.0f * d) + t * (ab * s + bb * t + 2.0f * e);
        }
    } else {
        if (s < 0.0f) {
            low = ab + d;
            high = bb + e;
            if (high > low) {
                numer = high - low;
                denom = a - 2.0f * ab + bb;
                if (numer >= denom) {
                    s = 1.0f;
                    t = 0.0f;
                    sqr = a + 2.0f * d;
                } else {
                    s = numer / denom;
                    t = 1.0f - s;
                    sqr = s * (a * s + ab * t + 2.0f * d) + t * (ab * s + bb * t + 2.0f * e);
                }
            } else {
                s = 0.0f;
                if (high <= 0.0f) {
                    t = 1.0f;
                    sqr = bb + 2.0f * e;
                } else if (e >= 0.0f) {
                    t = 0.0f;
                    sqr = 0.0f;
                } else {
                    t = -e / bb;
                    sqr = e * t;
                }
            }
        } else if (t < 0.0f) {
            low = ab + e;
            high = a + d;
            if (high > low) {
                numer = high - low;
                denom = a - 2.0f * ab + bb;
                if (numer >= denom) {
                    t = 1.0f;
                    s = 0.0f;
                    sqr = bb + 2.0f * e;
                } else {
                    t = numer / denom;
                    s = 1.0f - t;
                    sqr = s * (a * s + ab * t + 2.0f * d) + t * (ab * s + bb * t + 2.0f * e);
                }
            } else {
                t = 0.0f;
                if (high <= 0.0f) {
                    s = 1.0f;
                    sqr = a + 2.0f * d;
                } else if (d >= 0.0f) {
                    s = 0.0f;
                    sqr = 0.0f;
                } else {
                    s = -d / a;
                    sqr = d * s;
                }
            }
        } else {
            numer = bb + e - ab - d;
            if (numer <= 0.0f) {
                s = 0.0f;
                t = 1.0f;
                sqr = bb + 2.0f * e;
            } else {
                denom = a - 2.0f * ab + bb;
                if (numer >= denom) {
                    s = 1.0f;
                    t = 0.0f;
                    sqr = a + 2.0f * d;
                } else {
                    s = numer / denom;
                    t = 1.0f - s;
                    sqr = s * (a * s + ab * t + 2.0f * d) + t * (ab * s + bb * t + 2.0f * e);
                }
            }
        }
    }
    out[1] = s;
    out[2] = t;
    out[0] = 1.0f - s - t;
    sqr += dx * dx + dy * dy + dz * dz;
    return (sqr + fabsf(sqr)) * 0.5f;
}
