/* func_L01_0146D8 -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a polygon given relative to a point and finds the outline position
 * nearest to the origin in x and y. If the winding test shows the origin
 * outside, it writes that position and returns the squared distance. If the
 * origin is inside, it writes x and y as zero with the height of the polygon
 * plane there, limited to the lowest and highest vertex, and returns zero.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_00B1C0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float fabsf(float x);

float func_L01_0146D8(Vec3 *out, Vec3 *pts, int n, Vec3 *nrm, float d)
{
    float best = 10000.0f;
    float bx = 0.0f;
    float by = 0.0f;
    float bz = 0.0f;
    int prev = n - 1;
    int wind = 0;
    int i;
    float z;
    Vec3 *p = pts;

    for (i = 0; i < n; i++, p++) {
        float px = pts[prev].x;
        float py = pts[prev].y;
        float dx = p->x - px;
        float dy = p->y - py;
        float len2 = -(dx * dx + dy * dy);
        float dot = dx * px + dy * py;

        if (px * p->y > py * p->x)
            wind++;
        else
            wind--;
        if (dot > len2 && dot < 0.0f) {
            float t = dot / len2;
            float qx = px + dx * t;
            float qy = py + dy * t;
            float qz = pts[prev].z + (p->z - pts[prev].z) * t;
            float d2 = qx * qx + qy * qy;

            if (d2 < best) {
                best = d2;
                bx = qx;
                by = qy;
                bz = qz;
            }
        } else {
            float d2 = px * px + py * py;

            if (d2 < best) {
                best = d2;
                bx = px;
                by = py;
                bz = pts[prev].z;
            }
        }
        prev = i;
    }
    if (wind != n && wind != -n) {
        out->x = bx;
        out->y = by;
        out->z = bz;
        return best;
    }
    if (fabsf(nrm->z) > 0.001f) {
        float hi = pts[0].z;
        float lo = hi;
        int k;

        z = -d / nrm->z;
        for (k = 1; k < n; k++) {
            if (pts[k].z < lo)
                lo = pts[k].z;
            else if (pts[k].z > hi)
                hi = pts[k].z;
        }
        if (z < lo)
            z = lo;
        else if (z > hi)
            z = hi;
    } else {
        int k;

        z = pts[0].z;
        for (k = 1; k < n; k++) {
            if (pts[k].z < z)
                z = pts[k].z;
        }
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = z;
    return out->x;
}
