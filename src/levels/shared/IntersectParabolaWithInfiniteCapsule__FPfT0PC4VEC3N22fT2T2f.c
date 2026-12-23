/* IntersectParabolaWithInfiniteCapsule__FPfT0PC4VEC3N22fT2T2f -- 1248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first time at which a point moving on a parabola touches an
 * infinitely long capsule, and the position of the contact along its axis.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int MU_SolveQuartic__FPfffff(float *roots, float a, float b, float c, float d);

int IntersectParabolaWithInfiniteCapsule__FPfT0PC4VEC3N22fT2T2f(float *time, float *along, const VEC3 *pos, const VEC3 *vel,
    const VEC3 *acc, float maxTime, const VEC3 *base, const VEC3 *axis, float radius)
{
    float roots[4];
    float ax = axis->x;
    float ay = axis->y;
    float az = axis->z;
    float ux, uy, uz;
    float vx, vy, vz;
    float dx, dy, dz;
    float posU, posV, posAxis, posSq;
    float velU, velV, velAxis, velSq;
    float accU, accV, accAxis, accSq;
    float posVel;
    float radiusSq;
    float hit;

    if (ax * ax + az * az > 9.53674316e-07f) {
        float len = sqrtf(ax * ax + az * az);
        float inv = 1.0f / len;

        ux = az * inv;
        uy = 0.0f;
        uz = -ax * inv;
        vx = ay * uz;
        vy = len;
        vz = -ay * ux;
    } else {
        float len = sqrtf(ay * ay + az * az);
        float inv = 1.0f / len;

        vx = 0.0f;
        vy = az * inv;
        vz = -ay * inv;
        ux = len;
        uy = vz * ax;
        uz = -vy * ax;
    }

    dx = pos->x - base->x;
    dy = pos->y - base->y;
    dz = pos->z - base->z;
    posU = dx * ux + dy * uy + dz * uz;
    posV = dx * vx + dy * vy + dz * vz;
    posAxis = dx * ax + dy * ay + dz * az;
    velU = vel->x * ux + vel->y * uy + vel->z * uz;
    velV = vel->x * vx + vel->y * vy + vel->z * vz;
    velAxis = vel->x * ax + vel->y * ay + vel->z * az;
    accU = acc->x * ux + acc->y * uy + acc->z * uz;
    accV = acc->x * vx + acc->y * vy + acc->z * vz;
    accAxis = acc->x * ax + acc->y * ay + acc->z * az;
    accSq = accU * accU + accV * accV;
    velSq = velU * velU + velV * velV;
    posVel = posU * velU + posV * velV;
    posSq = posU * posU + posV * posV;
    radiusSq = radius * radius;

    if (fabsf(accSq) < 6.10351562e-05f) {
        if (velSq < 9.53674316e-07f) {
            if (posSq > radiusSq) {
                return 0;
            }
            hit = 0.0f;
        } else {
            float disc = posVel * posVel - velSq * (posSq - radiusSq);
            float root;
            float inv;
            float mid;
            float first;
            float second;

            if (disc < 0.0f) {
                return 0;
            }
            inv = 1.0f / velSq;
            mid = -posVel * inv;
            root = sqrtf(disc) * inv;
            first = mid - root;
            second = mid + root;
            if (first >= 0.0f && first <= maxTime) {
                hit = first;
            } else if (second >= 0.0f && second <= maxTime) {
                hit = second;
            } else {
                return 0;
            }
        }
    } else {
        float scale = 1.0f / accSq * 4.0f;
        float best;
        int count;
        int i;

        count = MU_SolveQuartic__FPfffff(roots, scale * (velU * accU + velV * accV),
            scale * (posU * accU + posV * accV + velSq), scale * (2.0f * posVel), scale * (posSq - radiusSq));
        best = 1.0e30f;
        for (i = 0; i < count; i++) {
            if (roots[i] >= 0.0f && roots[i] <= maxTime && roots[i] < best) {
                best = roots[i];
            }
        }
        hit = best;
        if (hit == 1.0e30f) {
            return 0;
        }
    }

    *time = hit;
    *along = posAxis + velAxis * hit + 0.5f * accAxis * hit * hit;
    return 1;
}
