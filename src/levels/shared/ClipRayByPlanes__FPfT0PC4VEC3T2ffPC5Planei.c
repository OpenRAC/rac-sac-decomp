/* ClipRayByPlanes__FPfT0PC4VEC3T2ffPC5Planei -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips a ray interval against a list of planes and writes the resulting
 * minimum and maximum parameters.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_11C718.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Plane {
    float n[3];
    float d;
} Plane;

extern float fabsf(float x);

void ClipRayByPlanes__FPfT0PC4VEC3T2ffPC5Planei(float *outMin, float *outMax, const VEC3 *a, const VEC3 *b,
                                                float tmax, float r, const Plane *planes, int count)
{
    const Plane *p;
    const Plane *end;
    float tmin;
    float s, num;
    float ax, ay, az, bx, by, bz;

    ax = a->x;
    ay = a->y;
    az = a->z;
    bx = b->x;
    by = b->y;
    bz = b->z;
    tmin = 0.0f;
    end = planes + count;
    for (p = planes; p != end; p++) {
        s = -(bx * p->n[0] + by * p->n[1] + bz * p->n[2]);
        if (fabsf(s) < 0.0009765625f) {
            continue;
        }
        num = p->d + (ax * p->n[0] + ay * p->n[1] + az * p->n[2]) - r;
        if (0.0f < s) {
            if (tmin * s < num) {
                if (num < tmax * s) {
                    tmax = num / s;
                }
            }
        } else {
            if (num < tmin * s) {
                if (tmax * s < num) {
                    tmin = num / s;
                }
            }
        }
    }
    *outMin = tmin;
    *outMax = tmax;
}
