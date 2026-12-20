/* GetRadiusFromPoints__FPC4VEC3T0i -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the distance from a centre point to the farthest point of a
 * VEC3 array (square root of the largest squared distance).
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern float sqrtf(float value);

float GetRadiusFromPoints__FPC4VEC3T0i(const VEC3 *centre, const VEC3 *points, int count)
{
    const VEC3 *end = points + count;
    const VEC3 *p;
    float cx = centre->x;
    float cy = centre->y;
    float cz = centre->z;
    float best = 0.0f;

    for (p = points; p != end; p++) {
        float dx = p->x - cx;
        float dy = p->y - cy;
        float dz = p->z - cz;
        float d2 = dx * dx + dy * dy + dz * dz;
        if (best < d2) {
            best = d2;
        }
    }
    return sqrtf(best);
}
